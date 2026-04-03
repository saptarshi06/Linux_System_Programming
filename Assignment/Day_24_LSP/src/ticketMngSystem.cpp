/*
Q. develope an application to manage bus ticket reservations for multiple routes. The system allows passengers to book seats by specifying the route and the number of travelers.

To ensure reliability, the application must implement custom exception handling. If a user attempts to book a seat on a route that is not serviced, a RouteUnavailableException should be thrown. If the requested number of travelers exceeds the available seats on the bus, a SeatCapacityExceededException must be raised.
Enter route: CityX-CityY

Enter number of passengers: 5

Error: Route 'CityX-CityY' is not available.


Enter route: CityA-CityB

Enter number of passengers: 50

Error: Requested seats (50) exceed available seats (40).
Enter route: CityA-CityC
Enter number of passengers: 5
Booking successful for route 'CityA-CityC'.
Seats remaining: 25
*/

#include <iostream>
#include <map>
#include <string>
#include <limits>
using namespace std;

// Custom exception route not available
class RouteUnavailableException
{
    string message;  // stores full error text

public:
    RouteUnavailableException(string route)
    {
        // builds error message using the invalid route
        message = "Error: Route '" + route + "' is not available.";
    }

    // returns error text to caller
    string what()
    {
        return message;
    }
};

// Custom exception seat capacity exceeded
class SeatCapacityExceededException
{
    string message;   // stores full error text

public:
    SeatCapacityExceededException(int requested, int available)
    {
        // embeds both requested and available seats in message
        message = "Error: Requested seats - " + to_string(requested) + "; Available seats - " + to_string(available);
    }

     // returns error text to caller
    string what()
    {
        return message;
    }
};

class BusReservationSystem
{
    // maps route name -> remaining seats
    map<string, int> routes;

public:
    BusReservationSystem()
    {
        // preloaded routes and their seat capacity
        routes["Kolkata-Banglore"] = 40;
        routes["Delhi-Mumbai"] = 30;
        routes["Chennai-Hyderabad"] = 50;
    }

    void printRoutes()
    {
        int idx = 1;
        cout << "---Available Route---" << endl;

        // iterates through all route-seat pairs
        for (auto it = routes.begin(); it != routes.end(); ++it, idx++)
        {
            cout << idx << ". " << it->first
                 << " | Total Seats: " << it->second << endl;
        }
    }
    void bookTicket(string route, int passengers)
    {
        // route existence check
        if (routes.find(route) == routes.end())
        {
            throw RouteUnavailableException(route);
        }

        // capacity check before deduction
        if (passengers > routes[route])
        {
            throw SeatCapacityExceededException(passengers, routes[route]);
        }

        // seat deduction after validations
        routes[route] -= passengers;
        cout << endl;
        cout << "Booking successful for route '" << route << "'." << endl;
        cout << "Seats remaining: " << routes[route] << endl;
    }

    void handleBooking()
    {
        while (true)
        {
            try
            {
                printRoutes();

                string route;
                int passengers;

                // takes full route string including hyphen
                cout << "Enter route: ";
                getline(cin, route);

                cout << "Enter number of passengers: ";
                cin >> passengers;

                // core booking call
                bookTicket(route, passengers);
            }
            catch (RouteUnavailableException e)
            {
                // handles invalid route case
                cout << e.what() << endl;
            }
            catch (SeatCapacityExceededException e)
            {
                // handles overbooking case
                cout << e.what() << endl;
            }

            char ch;
            cout << "Press y to book again, n to exit (y/n): ";
            cin >> ch;

            // clears leftover newline before next getline()
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << endl;
            if (ch == 'n')
            {
                // final state display before exit
                printRoutes();
                break;
            }
            if (ch == 'y')
            {
                continue;
            }
            // fallback for any other input
            cout << "Invalid input !! Try again" << endl;
        }
    }
};

int main()
{
    // object creation
    BusReservationSystem br1;
     // entry point for booking flow
    br1.handleBooking();
    return EXIT_SUCCESS;
}

/*
Output:
---Available Route---
1. Chennai-Hyderabad | Total Seats: 50
2. Delhi-Mumbai | Total Seats: 30
3. Kolkata-Banglore | Total Seats: 40
Enter route: kolkata-Banglore
Enter number of passengers: 40
Error: Route 'kolkata-Banglore' is not available.
Press y to book again, n to exit (y/n): k  

Invalid input !! Try again
---Available Route---
1. Chennai-Hyderabad | Total Seats: 50
2. Delhi-Mumbai | Total Seats: 30
3. Kolkata-Banglore | Total Seats: 40
Enter route: Kolkata-Banglore
Enter number of passengers: 40

Booking successful for route 'Kolkata-Banglore'.
Seats remaining: 0
Press y to book again, n to exit (y/n): n

---Available Route---
1. Chennai-Hyderabad | Total Seats: 50
2. Delhi-Mumbai | Total Seats: 30
3. Kolkata-Banglore | Total Seats: 0

*/
