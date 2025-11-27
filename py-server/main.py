from fastapi import FastAPI, HTTPException, Body, Depends
from fastapi.middleware.cors import CORSMiddleware
from fastapi.encoders import jsonable_encoder
from typing import List
import os
from dotenv import load_dotenv
from pydantic import BaseModel
from datetime import timedelta, datetime

from database import attendance_collection
from models import AttendanceSchema, AttendanceResponse
from auth import create_access_token, verify_token
from email_utils import send_login_email

load_dotenv()

app = FastAPI()

app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],  # Allows all origins
    allow_credentials=True,
    allow_methods=["*"],  # Allows all methods
    allow_headers=["*"],  # Allows all headers
)

TEACHER_ID = os.getenv("TEACHER_ID", "TEACHER123")
ADMIN_EMAIL = os.getenv("ADMIN_EMAIL", "admin@example.com")

class TeacherAccessRequest(BaseModel):
    teacher_id: str

class LoginRequest(BaseModel):
    token: str

@app.post("/teacher-access")
async def teacher_access(request: TeacherAccessRequest):
    if request.teacher_id != TEACHER_ID:
        raise HTTPException(status_code=401, detail="Invalid Teacher ID")
    
    token = create_access_token(data={"sub": ADMIN_EMAIL}, expires_delta=timedelta(minutes=2))
    await send_login_email(ADMIN_EMAIL, token)
    return {"message": "Login token sent to email"}

@app.post("/login")
async def login(request: LoginRequest):
    payload = verify_token(request.token)
    if not payload:
        raise HTTPException(status_code=401, detail="Invalid or expired token")
    token = create_access_token(data={"sub": ADMIN_EMAIL}, expires_delta=timedelta(minutes=60))
    return {"message": "Login successful", "user": payload["sub"], "token": token}

@app.post("/attendance", response_description="Add attendance record", response_model=AttendanceSchema)
async def add_attendance(attendance: AttendanceSchema = Body(...)):
    attendance = jsonable_encoder(attendance)
    print(attendance)
    new_attendance = await attendance_collection.insert_one(attendance)
    created_attendance = await attendance_collection.find_one({"_id": new_attendance.inserted_id})
    return created_attendance
    #return attendance

@app.get("/attendance/{class_id}", response_description="List attendance by class ID", response_model=List[AttendanceSchema])
async def get_attendance_by_class(class_id: str):
    attendance_list = []
    async for attendance in attendance_collection.find({"class_id": class_id}):
        attendance_list.append(attendance)
    return attendance_list

class ClassInfo(BaseModel):
    class_id: str
    last_active_date: datetime

@app.get("/classes", response_description="List all unique classes with date", response_model=List[ClassInfo])
async def get_classes():
    pipeline = [
        {
            "$group": {
                "_id": "$class_id",
                "last_active_date": {"$max": "$timestamp"}
            }
        },
        {
            "$project": {
                "_id": 0,
                "class_id": "$_id",
                "last_active_date": 1
            }
        },
        {
            "$sort": {"last_active_date": -1}
        }
    ]
    classes = await attendance_collection.aggregate(pipeline).to_list(length=None)
    return classes

@app.get("/", tags=["Root"])
async def read_root():
    return {"message": "Welcome to the Attendance API"}
