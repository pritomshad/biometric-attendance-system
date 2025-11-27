from pydantic import BaseModel, Field
from datetime import datetime
from typing import Optional

class AttendanceSchema(BaseModel):
    student_id: str = Field(...)
    class_id: str = Field(...)
    timestamp: datetime = Field(default_factory=datetime.now)

    class Config:
        json_schema_extra = {
            "example": {
                "student_id": "123456",
                "class_id": "CSE101"
            }
        }

class AttendanceResponse(BaseModel):
    id: str
    student_id: str
    class_id: str
    timestamp: datetime
