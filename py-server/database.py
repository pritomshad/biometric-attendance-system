import os
from dotenv import load_dotenv
import motor.motor_asyncio

load_dotenv()

MONGO_DETAILS = os.getenv("MONGO_DETAILS", "mongodb://localhost:27017")

client = motor.motor_asyncio.AsyncIOMotorClient(MONGO_DETAILS)

database = client.attendance_db

attendance_collection = database.get_collection("attendance_records")
