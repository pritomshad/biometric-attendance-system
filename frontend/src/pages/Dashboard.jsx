import { useState, useEffect } from 'react';
import axios from 'axios';
import { Link, useNavigate } from 'react-router-dom';
import { LogOut, BookOpen } from 'lucide-react';

const Dashboard = () => {
    const [classes, setClasses] = useState([]);
    const navigate = useNavigate();

    useEffect(() => {
        const fetchClasses = async () => {
            try {
                const response = await axios.get(`${import.meta.env.VITE_API_URL}/classes`);
                setClasses(response.data);
            } catch (error) {
                console.error('Error fetching classes:', error);
            }
        };
        fetchClasses();
    }, []);

    const handleLogout = () => {
        localStorage.removeItem('token');
        navigate('/login');
    };

    return (
        <div className="min-h-screen bg-forest-50">
            <nav className="bg-forest-600 text-white p-4 shadow-md">
                <div className="container mx-auto flex justify-between items-center">
                    <h1 className="text-2xl font-bold flex items-center gap-2">
                        <BookOpen size={24} />
                        Attendance Dashboard
                    </h1>
                    <button
                        onClick={handleLogout}
                        className="flex items-center gap-2 px-4 py-2 bg-forest-700 rounded hover:bg-forest-800 transition-colors"
                    >
                        <LogOut size={18} />
                        Logout
                    </button>
                </div>
            </nav>

            <main className="container mx-auto p-8">
                <h2 className="text-3xl font-bold text-forest-800 mb-8">Your Classes</h2>

                {classes.length === 0 ? (
                    <div className="text-center text-forest-600 text-xl mt-12">
                        No classes found. Start collecting attendance to see them here.
                    </div>
                ) : (
                    <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-6">
                        {classes.map((classItem) => (
                            <Link
                                key={classItem.class_id}
                                to={`/class/${classItem.class_id}`}
                                className="block p-6 bg-white rounded-lg shadow-md hover:shadow-xl transition-shadow border border-forest-100 hover:border-forest-300"
                            >
                                <div className="flex items-center justify-between mb-4">
                                    <div className="p-3 bg-forest-100 rounded-full text-forest-600">
                                        <BookOpen size={24} />
                                    </div>
                                    <span className="text-sm text-forest-400 font-medium">
                                        {new Date(classItem.last_active_date).toLocaleDateString()}
                                    </span>
                                </div>
                                <h3 className="text-xl font-bold text-forest-800">{classItem.class_id}</h3>
                                <p className="text-forest-500 mt-2">Click to view attendance</p>
                            </Link>
                        ))}
                    </div>
                )}
            </main>
        </div>
    );
};

export default Dashboard;
