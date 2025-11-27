import { useState, useEffect } from 'react';
import axios from 'axios';
import { useParams, Link } from 'react-router-dom';
import { ArrowLeft, Download, Check, X } from 'lucide-react';
import * as XLSX from 'xlsx';

const ClassDetails = () => {
    const { classId } = useParams();
    const [attendanceData, setAttendanceData] = useState([]);
    const [processedData, setProcessedData] = useState({ dates: [], students: [], matrix: {} });

    useEffect(() => {
        const fetchAttendance = async () => {
            try {
                const response = await axios.get(`${import.meta.env.VITE_API_URL}/attendance/${classId}`);
                setAttendanceData(response.data);
                processAttendanceData(response.data);
            } catch (error) {
                console.error('Error fetching attendance:', error);
            }
        };
        fetchAttendance();
    }, [classId]);

    const processAttendanceData = (data) => {
        // Extract unique dates and sort them
        const dates = [...new Set(data.map(item => new Date(item.timestamp).toLocaleDateString()))].sort();

        // Extract unique students
        const students = [...new Set(data.map(item => item.student_id))].sort();

        // Create a matrix: { studentId: { date: true/false } }
        const matrix = {};
        students.forEach(student => {
            matrix[student] = {};
            dates.forEach(date => {
                matrix[student][date] = false;
            });
        });

        data.forEach(item => {
            const date = new Date(item.timestamp).toLocaleDateString();
            if (matrix[item.student_id]) {
                matrix[item.student_id][date] = true;
            }
        });

        setProcessedData({ dates, students, matrix });
    };

    const handleExport = () => {
        const wsData = [
            ['Student ID', ...processedData.dates], // Header row
            ...processedData.students.map(student => [
                student,
                ...processedData.dates.map(date => processedData.matrix[student][date] ? 'Present' : 'Absent')
            ])
        ];

        const ws = XLSX.utils.aoa_to_sheet(wsData);
        const wb = XLSX.utils.book_new();
        XLSX.utils.book_append_sheet(wb, ws, 'Attendance');
        XLSX.writeFile(wb, `attendance_${classId}.xlsx`);
    };

    return (
        <div className="min-h-screen bg-forest-50 p-8">
            <div className="container mx-auto">
                <div className="flex justify-between items-center mb-8">
                    <div className="flex items-center gap-4">
                        <Link to="/dashboard" className="p-2 bg-white rounded-full shadow hover:bg-forest-100 text-forest-600">
                            <ArrowLeft size={24} />
                        </Link>
                        <h1 className="text-3xl font-bold text-forest-800">Class: {classId}</h1>
                    </div>
                    <button
                        onClick={handleExport}
                        className="flex items-center gap-2 px-4 py-2 bg-forest-600 text-white rounded hover:bg-forest-700 transition-colors shadow-md"
                    >
                        <Download size={20} />
                        Export to Excel
                    </button>
                </div>

                <div className="bg-white rounded-lg shadow-lg overflow-x-auto">
                    <table className="w-full border-collapse">
                        <thead>
                            <tr className="bg-forest-600 text-white">
                                <th className="p-4 text-left border-b border-forest-700 sticky left-0 bg-forest-600 z-10">Student ID</th>
                                {processedData.dates.map(date => (
                                    <th key={date} className="p-4 text-center border-b border-forest-700 min-w-[120px]">{date}</th>
                                ))}
                            </tr>
                        </thead>
                        <tbody>
                            {processedData.students.map((student, index) => (
                                <tr key={student} className={index % 2 === 0 ? 'bg-white' : 'bg-forest-50'}>
                                    <td className="p-4 font-medium text-forest-900 border-b border-forest-100 sticky left-0 bg-inherit">{student}</td>
                                    {processedData.dates.map(date => (
                                        <td key={`${student}-${date}`} className="p-4 text-center border-b border-forest-100">
                                            {processedData.matrix[student][date] ? (
                                                <div className="flex justify-center">
                                                    <Check className="text-green-600" size={20} />
                                                </div>
                                            ) : (
                                                <div className="flex justify-center">
                                                    <X className="text-red-400" size={20} />
                                                </div>
                                            )}
                                        </td>
                                    ))}
                                </tr>
                            ))}
                        </tbody>
                    </table>
                    {processedData.students.length === 0 && (
                        <div className="p-8 text-center text-forest-500">
                            No attendance records found for this class.
                        </div>
                    )}
                </div>
            </div>
        </div>
    );
};

export default ClassDetails;
