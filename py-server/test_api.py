import requests
import json

BASE_URL = "http://localhost:8000"

def test_add_attendance():
    url = f"{BASE_URL}/attendance"
    data = {
        "student_id": "TEST001",
        "class_id": "CLASS_A"
    }
    response = requests.post(url, json=data)
    print(f"POST /attendance status: {response.status_code}")
    print(f"Response: {response.json()}")
    return response.status_code == 200

def test_get_attendance():
    class_id = "CLASS_A"
    url = f"{BASE_URL}/attendance/{class_id}"
    response = requests.get(url)
    print(f"GET /attendance/{class_id} status: {response.status_code}")
    print(f"Response: {response.json()}")
    return response.status_code == 200

if __name__ == "__main__":
    if test_add_attendance() and test_get_attendance():
        print("All tests passed!")
    else:
        print("Some tests failed.")
