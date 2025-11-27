# Attendance System API

This is a FastAPI server for collecting attendance data from an Arduino device and storing it in MongoDB.

## Requirements

- Python 3.8+
- MongoDB running locally or accessible via a connection string.

## Setup

1.  Create a virtual environment:
    ```bash
    python3 -m venv venv
    source venv/bin/activate
    ```

2.  Install dependencies:
    ```bash
    pip install -r requirements.txt
    ```

3.  Set up MongoDB:
    - Ensure MongoDB is running on `localhost:27017`.
    - Or set the `MONGO_DETAILS` environment variable:
      ```bash
      export MONGO_DETAILS="mongodb://your-mongodb-host:27017"
      ```

## Running the Server

```bash
uvicorn main:app --reload
```

## API Endpoints

-   `POST /attendance`: Add a new attendance record.
    -   Body: `{"student_id": "123", "class_id": "CSE101"}`
-   `GET /attendance/{class_id}`: Get attendance records for a class.
