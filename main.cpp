
#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <limits>
using namespace std;

int main()
{
    int option;

    do
    {
        cout << endl;
        cout << "================================" << endl;
        cout << "     RUNNING PACE CALCULATOR     " << endl;
        cout << "================================" << endl;

        cout << "1. Calculate running pace" << endl;
        cout << "2. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> option;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Invalid input." << endl;
            continue;
        }

        if (option == 1)
        {
            double distance;
            int hours;
            int minutes;
            int seconds;
            int unit;

            cout << endl;
            cout << "Select distance unit:" << endl;
            cout << "1. Kilometers (km)" << endl;
            cout << "2. Miles (mi)" << endl;
            cout << "Enter your choice: ";
            cin >> unit;

            if (cin.fail() || (unit != 1 && unit != 2))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: Invalid selection." << endl;
                continue;
            }

            cout << "Enter distance: ";
            cin >> distance;

            cout << "Enter hours: ";
            cin >> hours;

            cout << "Enter minutes: ";
            cin >> minutes;

            cout << "Enter seconds: ";
            cin >> seconds;

            // Input validation
            if (cin.fail() || !isfinite(distance) ||
                distance <= 0 || hours < 0 ||
                minutes < 0 || minutes >= 60 ||
                seconds < 0 || seconds >= 60 ||
                (hours == 0 && minutes == 0 && seconds == 0))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Error: Please enter valid distance and time."
                     << endl;
                continue;
            }

            // Convert miles to kilometers
            if (unit == 2)
            {
                distance = distance * 1.609344;
            }

            // Calculate total time
            double totalSeconds = (hours * 3600.0)
                                + (minutes * 60.0)
                                + seconds;

            double totalHours = totalSeconds / 3600.0;

            // Calculate pace and speed in kilometers
            double pace = totalSeconds / distance;
            double averageSpeed = distance / totalHours;

            // Calculate pace and speed in miles
            double distanceMiles = distance / 1.609344;
            double paceMiles = totalSeconds / distanceMiles;
            double speedMiles = distanceMiles / totalHours;

            // Check that calculated times are representable
            if (!isfinite(pace) || !isfinite(paceMiles) ||
                !isfinite(averageSpeed) || !isfinite(speedMiles) ||
                pace * 42.195 >= numeric_limits<int>::max())
            {
                cout << "Error: Values are out of range." << endl;
                continue;
            }

            int roundedPace = round(pace);
            int paceMinutes = roundedPace / 60;
            int paceSeconds = roundedPace % 60;

            int roundedPaceMiles = round(paceMiles);
            int mileMinutes = roundedPaceMiles / 60;
            int mileSeconds = roundedPaceMiles % 60;

            // Display running statistics
            cout << endl;
            cout << "================================" << endl;
            cout << "        RUNNING RESULTS         " << endl;
            cout << "================================" << endl;

            cout << fixed << setprecision(2);

            cout << "Distance: " << distance << " km" << endl;
            cout << "Distance: " << distanceMiles << " mi" << endl;

            cout << "Average pace: " << paceMinutes << ":"
                 << setfill('0') << setw(2) << paceSeconds
                 << " min/km" << endl;

            cout << "Average pace: " << mileMinutes << ":"
                 << setw(2) << mileSeconds
                 << " min/mile" << endl;

            cout << "Average speed: " << averageSpeed
                 << " km/h" << endl;

            cout << "Average speed: " << speedMiles
                 << " mph" << endl;

            // Race time projections
            double raceDistances[] = {5.0, 10.0, 21.0975, 42.195};

            string raceNames[] = {
                "5K", "10K", "Half Marathon", "Marathon"
            };

            cout << endl;
            cout << "================================" << endl;
            cout << "     RACE TIME PROJECTIONS      " << endl;
            cout << "================================" << endl;

            for (int i = 0; i < 4; i++)
            {
                int raceTime = round(pace * raceDistances[i]);

                int raceHours = raceTime / 3600;
                int raceMinutes = (raceTime % 3600) / 60;
                int raceSeconds = raceTime % 60;

                cout << raceNames[i] << ": "
                     << raceHours << ":"
                     << setfill('0') << setw(2) << raceMinutes << ":"
                     << setw(2) << raceSeconds << endl;
            }

            cout << endl;
            cout << "Projections assume a constant running pace."
                 << endl;
        }
        else if (option == 2)
        {
            cout << endl;
            cout << "Thank you for using Running Pace Calculator!"
                 << endl;
            cout << "Happy running!" << endl;
        }
        else
        {
            cout << "Error: Invalid selection." << endl;
        }

    } while (option != 2);

    return 0;
}
