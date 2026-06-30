#include <iostream>
#include <string>
#include <iomanip>
#include <climits>

using namespace std;

// ======================================================
//                RIDE STRUCT
// ======================================================

struct Ride
{
    int rideID;
    string customerName;
    string pickup;
    string destination;

    // Date
    int day;
    int month;
    int year;

    // Time
    int hour;
    int minute;
};

// ======================================================
//                LINKED LIST NODE
// ======================================================

struct node
{
    Ride data;
    node* next;
};

// ======================================================
//            CONVERT TIME FUNCTION
// ======================================================

long long convertTime(Ride r)
{
    return
        r.year  * 100000000LL +
        r.month * 1000000LL   +
        r.day   * 10000LL     +
        r.hour  * 100LL       +
        r.minute;
}

// ======================================================
//            SORTED INSERTION FUNCTION
// ======================================================

void insert_sorted(node*& list, Ride r)
{
    node* p = new node;
    p->data = r;
    p->next = NULL;

    long long newTime = convertTime(r);

    // CASE 1: Empty list
    if(list == NULL)
    {
        list = p;
        return;
    }

    // CASE 2: Insert before head
    long long headTime = convertTime(list->data);

    if(newTime < headTime)
    {
        p->next = list;
        list = p;
        return;
    }

    // CASE 3: Insert in middle or end
    node* q = list;

    while(q->next != NULL &&
          convertTime(q->next->data) < newTime)
    {
        q = q->next;
    }

    p->next = q->next;
    q->next = p;
}

// ======================================================
//              DELETE RIDE FUNCTION
// ======================================================

void delete_ride2(node*& list, int id)
{
    if(list == NULL)
    {
        cout << "List is empty\n";
        return;
    }

    // Delete head node
    if(list->data.rideID == id)
    {
        node* temp = list;
        list = list->next;
        delete temp;

        return;
    }

    node* prev = list;
    node* curr = list->next;

    while(curr != NULL)
    {
        if(curr->data.rideID == id)
        {
            prev->next = curr->next;
            delete curr;

            return;
        }

        prev = curr;
        curr = curr->next;
    }


}
void delete_ride(node*& list, int id)
{
    if(list == NULL)
    {
        cout << "List is empty\n";
        return;
    }

    // Delete head node
    if(list->data.rideID == id)
    {
        node* temp = list;
        list = list->next;
        delete temp;

        cout << "Ride deleted successfully\n";
        return;
    }

    node* prev = list;
    node* curr = list->next;

    while(curr != NULL)
    {
        if(curr->data.rideID == id)
        {
            prev->next = curr->next;
            delete curr;

            cout << "Ride deleted successfully\n";
            return;
        }

        prev = curr;
        curr = curr->next;
    }

    cout << "Ride ID not found\n";
}
// ======================================================
//              DISPLAY FUNCTION
// ======================================================

void display_all(node* list)
{
    if(list == NULL)
    {
        cout << "No rides booked\n";
        return;
    }

    node* q = list;

    while(q != NULL)
    {
        cout << "\nRide ID    : " << q->data.rideID << endl;
        cout << "Customer   : " << q->data.customerName << endl;
        cout << "Pickup     : " << q->data.pickup << endl;
        cout << "Destination: " << q->data.destination << endl;

        cout << "Date       : "
             << setfill('0') << setw(2) << q->data.day << "/"
             << setfill('0') << setw(2) << q->data.month << "/"
             << q->data.year << endl;

        cout << "Time       : "
             << setfill('0') << setw(2) << q->data.hour << ":"
             << setfill('0') << setw(2) << q->data.minute << endl;

        cout << "------------------------\n";

        q = q->next;
    }
}

// ======================================================
//              ROUTE FINDER
// ======================================================

const int NUM_LOCATIONS = 7;
string locations[NUM_LOCATIONS] = {
    "airport",
    "mall",
    "train station",
    "hospital",
    "university",
    "market",
    "park"
};
int getLocationIndex(string name)
{
    for(int i = 0; i < NUM_LOCATIONS; i++)
    {
        if(locations[i] == name)
            return i;
    }
    return -1;
}



int dist[NUM_LOCATIONS][NUM_LOCATIONS] = {
    {  0,  4,  6,  8,  0,  0,  0 },
    {  4,  0,  0,  7,  5,  0,  0 },
    {  6,  0,  0,  3,  0,  5,  0 },
    {  8,  7,  3,  0,  9,  4,  6 },
    {  0,  5,  0,  9,  0,  0,  3 },
    {  0,  0,  5,  4,  0,  0,  0 },
    {  0,  0,  0,  6,  3,  0,  0 }
};

// ======================================================
//              MIN DISTANCE NODE
// ======================================================

int minDistanceNode(int d[], bool visited[])
{
    int minVal = INT_MAX;
    int minIndex = -1;

    for(int i = 0; i < NUM_LOCATIONS; i++)
    {
        if(!visited[i] && d[i] < minVal)
        {
            minVal = d[i];
            minIndex = i;
        }
    }

    return minIndex;
}

// ======================================================
//                    DIJKSTRA
// ======================================================

void dijkstra(int src, int dest)
{
    int d[NUM_LOCATIONS];
    bool visited[NUM_LOCATIONS];
    int prev[NUM_LOCATIONS];

    for(int i = 0; i < NUM_LOCATIONS; i++)
    {
        d[i] = INT_MAX;
        visited[i] = false;
        prev[i] = -1;
    }

    d[src] = 0;

    for(int count = 0; count < NUM_LOCATIONS - 1; count++)
    {
        int u = minDistanceNode(d, visited);

        if(u == -1)
            break;

        visited[u] = true;

        if(u == dest)
            break;  //reached

        for(int v = 0; v < NUM_LOCATIONS; v++)
        {
            if(visited[v])
                continue;

            if(dist[u][v] == 0)
                continue;

            if(d[u] == INT_MAX)
                continue;

            int newDist = d[u] + dist[u][v];

            if(newDist < d[v])
            {
                d[v] = newDist;
                prev[v] = u;
            }
        }
    }

    if(d[dest] == INT_MAX)
    {
        cout << "No route found.\n";
        return;
    }

    cout << "\n=== Shortest Route ===\n";
    cout << "From     : " << locations[src] << endl;
    cout << "To       : " << locations[dest] << endl;
    cout << "Distance : " << d[dest] << " km\n";

    int path[NUM_LOCATIONS];
    int pathLen = 0;
    int curr = dest;

    while(curr != -1)
    {
        path[pathLen++] = curr;  //backward
        curr = prev[curr];
    }

    cout << "Route    : ";

    for(int i = pathLen - 1; i >= 0; i--)
    {
        cout << locations[path[i]];

        if(i > 0)
            cout << " -> ";
    }

    cout << endl;
}

// ======================================================
//                ROUTE MENU
// ======================================================

void showRouteMenu()  //if choice=1
{
    cout << "\n--- Route Finder ---\n";

    for(int i = 0; i < NUM_LOCATIONS; i++)
    {
        cout << i << ". " << locations[i] << endl;
    }

    int src, dest;

    cout << "Enter pickup location number: ";
    cin >> src;

    cout << "Enter dropoff location number: ";
    cin >> dest;

    if(src < 0 || src >= NUM_LOCATIONS ||
       dest < 0 || dest >= NUM_LOCATIONS)
    {
        cout << "Invalid locations.\n";
        return;
    }

    if(src == dest)
    {
        cout << "Pickup and dropoff cannot be same.\n";
        return;
    }

    dijkstra(src, dest);   //272
}

// ======================================================
//                  QUEUE
// ======================================================

struct QueueNode
{
    Ride data;
    QueueNode* next;
};

struct RideQueue
{
    QueueNode* front;
    QueueNode* rear;

    RideQueue()
    {
        front = NULL;
        rear = NULL;
    }

    void enqueue(Ride r)
    {
        QueueNode* p = new QueueNode;

        p->data = r;
        p->next = NULL;

        if(rear == NULL)
        {
            front = rear = p;
        }
        else
        {
            rear->next = p;
            rear = p;
        }
    }

    Ride peek()
    {
        Ride r;

        if(front == NULL)
            return r;

        return front->data;
    }

    Ride dequeue()
    {
        QueueNode* temp = front;

        Ride r = front->data;

        front = front->next;

        if(front == NULL)
            rear = NULL;

        delete temp;

        return r;
    }

    bool isEmpty()
    {
        return front == NULL;
    }

    void display()
    {
        if(isEmpty())
        {
            cout << "No upcoming rides in queue.\n";
            return;
        }

        QueueNode* q = front;

        cout << "\n--- Upcoming Rides ---\n";

        while(q != NULL)
        {
            cout << "Ride ID: " << q->data.rideID
                 << " | " << q->data.customerName
                 << " | " << q->data.pickup
                 << " -> " << q->data.destination
                 << " | " << q->data.day << "/"
                 << q->data.month << "/"
                 << q->data.year
                 << " " << q->data.hour << ":"
                 << q->data.minute
                 << endl;

            q = q->next;
        }
    }
};
void delete_from_queue(RideQueue& queue, int id)
{
    if(queue.front == NULL)
        return;

    // delete front
    if(queue.front->data.rideID == id)
    {
        QueueNode* temp = queue.front;
        queue.front = queue.front->next;

        if(queue.front == NULL)
            queue.rear = NULL;

        delete temp;
        return;
    }

    QueueNode* prev = queue.front;
    QueueNode* curr = queue.front->next;

    while(curr != NULL)
    {
        if(curr->data.rideID == id)
        {
            prev->next = curr->next;

            if(curr == queue.rear)
                queue.rear = prev;

            delete curr;
            return;
        }

        prev = curr;
        curr = curr->next;
    }
}
// ======================================================
//                    STACK
// ======================================================

struct StackNode
{
    Ride data;
    StackNode* next;
};

struct RideHistory
{
    StackNode* top;

    RideHistory()
    {
        top = NULL;
    }

    void push(Ride r)
    {
        StackNode* p = new StackNode;

        p->data = r;
        p->next = top;

        top = p;
    }

    void display()
    {
        if(top == NULL)
        {
            cout << "No ride history yet.\n";
            return;
        }

        StackNode* q = top;

        int count = 1;

        while(q != NULL)
        {
            cout << "\n[" << count++ << "] Ride ID: "
                 << q->data.rideID;

            cout << "\nCustomer: "
                 << q->data.customerName;

            cout << "\n"
                 << q->data.pickup
                 << " -> "
                 << q->data.destination;

            cout << "\n"
                 << q->data.day << "/"
                 << q->data.month << "/"
                 << q->data.year;

            cout << "\n------------------------";

            q = q->next;
        }

        cout << endl;
    }
};

// ======================================================
//                GLOBAL RIDE ID
// ======================================================

int nextID = 1;

// ======================================================
//                INPUT RIDE
// ======================================================
// ======================================================
//              VALID DATE CHECK
// ======================================================

bool isValidDate(int day, int month, int year)
{
    // Current allowed date:
    // May 2026 onwards only

    if(year < 2026)
        return false;

    if(year == 2026 && month < 5)
        return false;

    if(month < 1 || month > 12)
        return false;

    if(day < 1 || day > 31)
        return false;

    return true;
}
Ride inputRide()
{
    Ride r;



    cout << "Customer name: ";
    cin.ignore(1000, '\n');
    getline(cin, r.customerName);

    cout << "Pickup location: ";
    getline(cin, r.pickup);

    cout << "Destination: ";
    getline(cin, r.destination);

    cout << "Date (day month year): ";
cin >> r.day >> r.month >> r.year;

while(!isValidDate(r.day, r.month, r.year))
{
    cout << "Invalid date. Enter again: ";
    cin >> r.day >> r.month >> r.year;
}

cout << "Time (hour minute, 24hr): ";
cin >> r.hour >> r.minute;

return r;
}

// ======================================================
//                    MAIN
// ======================================================
// ======================================================
//          SORTED ENQUEUE FOR QUEUE
// ======================================================

void enqueue_sorted(RideQueue& queue, Ride r)
{
    QueueNode* p = new QueueNode;

    p->data = r;
    p->next = NULL;

    long long newTime = convertTime(r);

    // CASE 1: Empty queue
    if(queue.front == NULL)
    {
        queue.front = queue.rear = p;
        return;
    }

    // CASE 2: Insert at front
    long long frontTime = convertTime(queue.front->data);

    if(newTime < frontTime)
    {
        p->next = queue.front;
        queue.front = p;
        return;
    }

    // CASE 3: Insert in middle/end
    QueueNode* q = queue.front;

    while(q->next != NULL &&
          convertTime(q->next->data) < newTime)
    {
        q = q->next;
    }

    p->next = q->next;
    q->next = p;

    // Update rear if inserted at end
    if(p->next == NULL)
    {
        queue.rear = p;
    }
}
// ======================================================
//          VALID LOCATION CHECK
// ======================================================

bool isValidLocation(string loc)
{
    for(int i = 0; i < NUM_LOCATIONS; i++)
    {
        if(loc == locations[i])
            return true;
    }

    return false;
}
int main()
{
    node* rideList = NULL;

    RideQueue queue;

    RideHistory history; //stack

    int choice;

    do
    {   cout<<endl;
        cout<<"  ========================================"<<endl;
        cout <<"|| "<<"====== Ride Scheduling System ======"<<"   ||"<<endl;
        cout <<"|| "<< "1. Book a Ride"<<"                         ||"<<endl;
        cout <<"|| "<< "2. View All Bookings"<<"                   ||"<<endl;
        cout <<"|| "<< "3. View Upcoming Rides"<<"                 ||"<<endl;
        cout <<"|| "<< "4. Start the Ride"<<"                      ||"<<endl;
        cout <<"|| "<< "5. View Ride History"<<"                   ||"<<endl;
        cout <<"|| "<< "6. Cancel a Ride"<<"                       ||"<<endl;
        cout <<"|| "<< "0. Exit"<<"                                ||"<<endl;
        cout <<"  ========================================="<<endl;
       cout << "Enter choice: ";

while(!(cin >> choice))
{
    cout << "Invalid input. Enter a number (0-6): ";

    cin.clear();
    cin.ignore(1000, '\n');
}
if(choice < 0 || choice > 6)
{
    cout << "Invalid option. Try again.\n";
    continue;
}

        if(choice == 1)
        {
            cout<<"\nAvailable Locations are: "<<endl;
            cout<<"-------------------------------------------------------------------"<<endl;
            cout<<"airport, mall, train station, hospital, university, market, park\n";
            cout<<"-------------------------------------------------------------------\n";
            cout<<endl;
            Ride r = inputRide();

// CHECK VALID LOCATIONS
if(!isValidLocation(r.pickup) ||
   !isValidLocation(r.destination))
{
    cout << "\nCannot book ride. Invalid location.\n";
}
    else
{
    r.rideID = nextID++;

    insert_sorted(rideList, r);

    enqueue_sorted(queue, r);

    cout << "\nRide booked! ID: "
         << r.rideID << endl;

    // ---- AUTO ROUTE CALCULATION ----
    int src = getLocationIndex(r.pickup);
    int dest = getLocationIndex(r.destination);

    dijkstra(src, dest);
}

// ---- AUTO ROUTE CALCULATION ----

        }

        else if(choice == 2)
        {
            display_all(rideList);
        }

        else if(choice == 3)
        {
            queue.display();
        }

        else if(choice == 4)
        {
            if(queue.isEmpty())
            {
                cout << "No rides to process.\n";
            }
            else
            {
                Ride r = queue.dequeue();

                // check if ride still exists
                node* temp = rideList;

                bool found = false;

                while(temp != NULL)
                {
                    if(temp->data.rideID == r.rideID)
                    {
                        found = true;
                        break;
                    }

                    temp = temp->next;
                }

                if(found)
                {
                    delete_ride2(rideList, r.rideID);

                    history.push(r);

                    cout << "Ride "
                         << r.rideID
                         << " is in progress.\n";
                }
            }
        }

        else if(choice == 5)
        {   cout<<"History: "<<endl;
            history.display();
        }

        else if(choice == 6)
        {
            int id;

            cout << "Enter Ride ID to cancel: ";
            cin >> id;

            delete_ride(rideList,id);
            delete_from_queue(queue, id);

        }

    }
    while(choice != 0);

    cout << "Goodbye!\n";

    return 0;
}

