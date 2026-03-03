#include <iostream>
#include <string>
using namespace std;

// Struct for movie details
struct Movie {
    string name;
    string genre;
    int duration; // Duration in minutes
};

// Node for the seat linked list
struct SeatNode {
    int seatNumber;
    bool isBooked;
    string customerName;
    string paymentMethod;
    string movieName; // Field for movie
    SeatNode* next;
};

// Node for the waiting queue
struct WaitNode {
    string customerName;
    string movieName; // Field for movie preference
    WaitNode* next;
};

// Node for the booking history stack
struct BookingNode {
    string action;
    BookingNode* next;
};

// Node for the seat assignment queue
struct SeatQueueNode {
    int seatNumber;
    SeatQueueNode* next;
};

// Class to manage the Movie Ticket Booking System
class TicketBookingSystem {
private:
    SeatNode* seatHead; // Head of seat linked list
    WaitNode* waitFront; // Front of waiting queue
    WaitNode* waitRear; // Rear of waiting queue
    BookingNode* bookingHistory; // Top of booking history stack
    SeatQueueNode* seatQueueFront; // Front of seat assignment queue
    SeatQueueNode* seatQueueRear; // Rear of seat assignment queue
    Movie movies[2]; // Array of movies
    int totalSeats;
    const double ticketPrice = 100.0; // Fixed ticket price in ETB

public:
    // Constructor to initialize seats, movies, and seat queue
    TicketBookingSystem(int numb) {
        totalSeats = numb;
        seatHead = nullptr;
        waitFront = nullptr;
        waitRear = nullptr;
        bookingHistory = nullptr;
        seatQueueFront = nullptr;
        seatQueueRear = nullptr;

        // Initialize movies
        movies[0] = {"Titanic", "Romantic", 194}; // 3 hours 14 minutes
        movies[1] = {"Avengers", "Action", 143};  // 2 hours 23 minutes

        // Initialize seats as available
        for (int i = 1; i <= numb; i++) {
            SeatNode* newSeat = new SeatNode;
            newSeat->seatNumber = i;
            newSeat->isBooked = false;
            newSeat->customerName = "";
            newSeat->paymentMethod = "";
            newSeat->movieName = "";
            newSeat->next = seatHead;
            seatHead = newSeat;

            // Add seat number to seat queue
            SeatQueueNode* newQueueNode = new SeatQueueNode;
            newQueueNode->seatNumber = i;
            newQueueNode->next = nullptr;
            if (seatQueueRear == nullptr) {
                seatQueueFront = seatQueueRear = newQueueNode;
            } else {
                seatQueueRear->next = newQueueNode;
                seatQueueRear = newQueueNode;
            }
        }
    }

    // Destructor to free memory
    ~TicketBookingSystem() {
        // Free seat linked list
        SeatNode* current = seatHead;
        while (current != nullptr) {
            SeatNode* temp = current;
            current = current->next;
            delete temp;
        }

        // Free waiting queue
        WaitNode* currentWait = waitFront;
        while (currentWait != nullptr) {
            WaitNode* temp = currentWait;
            currentWait = currentWait->next;
            delete temp;
        }

        // Free booking history stack
        BookingNode* currentBooking = bookingHistory;
        while (currentBooking != nullptr) {
            BookingNode* temp = currentBooking;
            currentBooking = currentBooking->next;
            delete temp;
        }

        // Free seat assignment queue
        SeatQueueNode* currentQueue = seatQueueFront;
        while (currentQueue != nullptr) {
            SeatQueueNode* temp = currentQueue;
            currentQueue = currentQueue->next;
            delete temp;
        }
    }

    // Display available movies
    void displayMovies() {
        cout << "\nAvailable Movies:\n";
        for (int i = 0; i < 2; i++) {
            cout << (i + 1) << ". " << movies[i].name << " (Genre: " << movies[i].genre 
                 << ", Duration: " << movies[i].duration << " minutes)" << endl;
        }
    }

    // Display seats sorted by seat number
    void displaySeats() {
        // Count seats
        int count = 0;
        SeatNode* current = seatHead;
        while (current != nullptr) {
            count++;
            current = current->next;
        }

        // Create array to store seat pointers
        SeatNode** seatArray = new SeatNode*[count];
        current = seatHead;
        for (int i = 0; i < count; i++) {
            seatArray[i] = current;
            current = current->next;
        }

        // Bubble sort by seat number
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (seatArray[j]->seatNumber > seatArray[j + 1]->seatNumber) {
                    SeatNode* temp = seatArray[j];
                    seatArray[j] = seatArray[j + 1];
                    seatArray[j + 1] = temp;
                }
            }
        }

        // Display sorted seats
        cout << "\nSeat Status (Sorted by Seat Number):\n";
        for (int i = 0; i < count; i++) {
            cout << "Seat " << seatArray[i]->seatNumber << ": ";
            if (seatArray[i]->isBooked)
                cout << "Booked by " << seatArray[i]->customerName << " for " 
                     << seatArray[i]->movieName << " (Paid via " << seatArray[i]->paymentMethod << ")" << endl;
            else
                cout << "Available" << endl;
        }

        // Free the temporary array
        delete[] seatArray;
    }

    // Display waiting queue
    void displayWaitingQueue() {
        cout << "\nWaiting Queue:\n";
        if (waitFront == nullptr) {
            cout << "No customers in waiting queue." << endl;
            return;
        }
        WaitNode* current = waitFront;
        int position = 1;
        while (current != nullptr) {
            cout << position << ". " << current->customerName << " (Movie: " << current->movieName << ")" << endl;
            current = current->next;
            position++;
        }
    }

    // Display booking history (stack)
    void displayBookingHistory() {
        cout << "\nBooking History (Most Recent First):\n";
        if (bookingHistory == nullptr) {
            cout << "No booking actions recorded." << endl;
            return;
        }
        BookingNode* current = bookingHistory;
        int index = 1;
        while (current != nullptr) {
            cout << index << ". " << current->action << endl;
            current = current->next;
            index++;
        }
    }

    // Add to front of waiting list
    void addToFront(string customerName, string movieName) {
        WaitNode* newWait = new WaitNode;
        newWait->customerName = customerName;
        newWait->movieName = movieName;
        newWait->next = waitFront;
        waitFront = newWait;
        if (waitRear == nullptr) {
            waitRear = newWait;
        }
        string action = "Added " + customerName + " to front of waiting queue for " + movieName;
        pushBookingHistory(action);
        cout << customerName << " added to front of waiting queue for " << movieName << "." << endl;
    }

    // Add to middle of waiting list
    void addToMiddle(string customerName, string movieName) {
        if (waitFront == nullptr) {
            addToFront(customerName, movieName); // If empty, add to front
            return;
        }

        // Count nodes to find middle
        int count = 0;
        WaitNode* current = waitFront;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        int middle = count / 2;

        // Create new node
        WaitNode* newWait = new WaitNode;
        newWait->customerName = customerName;
        newWait->movieName = movieName;

        // If only one node, add after it
        if (count == 1) {
            newWait->next = nullptr;
            waitFront->next = newWait;
            waitRear = newWait;
        } else {
            // Find node before middle
            current = waitFront;
            for (int i = 0; i < middle - 1 && current != nullptr; i++) {
                current = current->next;
            }
            if (current != nullptr) {
                newWait->next = current->next;
                current->next = newWait;
                if (newWait->next == nullptr) {
                    waitRear = newWait;
                }
            }
        }
        string action = "Added " + customerName + " to middle of waiting queue for " + movieName;
        pushBookingHistory(action);
        cout << customerName << " added to middle of waiting queue for " << movieName << "." << endl;
    }

    // Add to end of waiting list
    void addToEnd(string customerName, string movieName) {
        WaitNode* newWait = new WaitNode;
        newWait->customerName = customerName;
        newWait->movieName = movieName;
        newWait->next = nullptr;
        if (waitRear == nullptr) {
            waitFront = waitRear = newWait;
        } else {
            waitRear->next = newWait;
            waitRear = newWait;
        }
        string action = "Added " + customerName + " to end of waiting queue for " + movieName;
        pushBookingHistory(action);
        cout << customerName << " added to end of waiting queue for " << movieName << "." << endl;
    }

    // Delete from front of waiting list
    void deleteFromFront() {
        if (waitFront == nullptr) {
            cout << "Waiting queue is empty." << endl;
            return;
        }
        WaitNode* temp = waitFront;
        string customerName = temp->customerName;
        string movieName = temp->movieName;
        waitFront = waitFront->next;
        if (waitFront == nullptr) {
            waitRear = nullptr;
        }
        string action = "Removed " + customerName + " from front of waiting queue for " + movieName;
        pushBookingHistory(action);
        cout << customerName << " removed from front of waiting queue for " << movieName << "." << endl;
        delete temp;
    }

    // Delete from middle of waiting list
    void deleteFromMiddle(string customerName) {
        if (waitFront == nullptr) {
            cout << "Waiting queue is empty." << endl;
            return;
        }

        // Special case: front node
        if (waitFront->customerName == customerName) {
            deleteFromFront();
            return;
        }

        WaitNode* current = waitFront;
        WaitNode* prev = nullptr;
        while (current != nullptr && current->customerName != customerName) {
            prev = current;
            current = current->next;
        }

        if (current == nullptr) {
            cout << "Customer " << customerName << " not found in waiting queue." << endl;
            return;
        }

        prev->next = current->next;
        if (current == waitRear) {
            waitRear = prev;
        }
        string movieName = current->movieName;
        string action = "Removed " + customerName + " from middle of waiting queue for " + movieName;
        pushBookingHistory(action);
        cout << customerName << " removed from middle of waiting queue for " << movieName << "." << endl;
        delete current;
    }

    // Delete from end of waiting list
    void deleteFromEnd() {
        if (waitFront == nullptr) {
            cout << "Waiting queue is empty." << endl;
            return;
        }

        if (waitFront == waitRear) {
            deleteFromFront();
            return;
        }

        WaitNode* current = waitFront;
        WaitNode* prev = nullptr;
        while (current->next != nullptr) {
            prev = current;
            current = current->next;
        }

        string customerName = current->customerName;
        string movieName = current->movieName;
        prev->next = nullptr;
        waitRear = prev;
        string action = "Removed " + customerName + " from end of waiting queue for " + movieName;
        pushBookingHistory(action);
        cout << customerName << " removed from end of waiting queue for " << movieName << "." << endl;
        delete current;
    }

    // Book a ticket
    void bookTicket(string customerName) {
        // Prompt for movie selection
        int movieChoice;
        string movieName;
        cout << "\nSelect a movie:\n";
        displayMovies();
        cout << "Enter choice (1-2): ";
        cin >> movieChoice;
        cin.ignore(); // Clear newline from input buffer
        if (movieChoice < 1 || movieChoice > 2) {
            cout << "Invalid movie choice. Booking cancelled." << endl;
            return;
        }
        movieName = movies[movieChoice - 1].name;

        // Prompt for payment method
        int paymentChoice;
        string paymentMethod;
        cout << "Ticket price for " << movieName << ": " << ticketPrice << " ETB\n";
        cout << "Select payment method:\n";
        cout << "1. Telebirr\n2. CBE Birr\n3. Cash\nEnter choice (1-3): ";
        cin >> paymentChoice;
        cin.ignore(); // Clear newline from input buffer

        switch (paymentChoice) {
            case 1:
                paymentMethod = "Telebirr";
                break;
            case 2:
                paymentMethod = "CBE Birr";
                break;
            case 3:
                paymentMethod = "Cash";
                break;
            default:
                cout << "Invalid payment method. Booking cancelled." << endl;
                return;
        }

        // Simulate payment processing
        cout << "Processing payment of " << ticketPrice << " ETB via " << paymentMethod << "...\n";
        cout << "Payment successful via " << paymentMethod << ".\n";

        // Check for available seat in seat queue
        if (seatQueueFront != nullptr) {
            // Get seat number from front of queue
            int seatNumber = seatQueueFront->seatNumber;
            SeatQueueNode* temp = seatQueueFront;
            seatQueueFront = seatQueueFront->next;
            if (seatQueueFront == nullptr) seatQueueRear = nullptr;
            delete temp;

            // Find the seat in the linked list and book it
            SeatNode* current = seatHead;
            while (current != nullptr && current->seatNumber != seatNumber) {
                current = current->next;
            }
            if (current != nullptr && !current->isBooked) {
                current->isBooked = true;
                current->customerName = customerName;
                current->paymentMethod = paymentMethod;
                current->movieName = movieName;
                string action = "Booked seat " + to_string(current->seatNumber) + " for " + 
                                customerName + " for " + movieName + " via " + paymentMethod;
                pushBookingHistory(action);
                cout << "Seat " << current->seatNumber << " booked for " << customerName 
                     << " for " << movieName << " via " << paymentMethod << endl;
                return;
            }
        }

        // No seats available, add to waiting queue
        WaitNode* newWait = new WaitNode;
        newWait->customerName = customerName;
        newWait->movieName = movieName;
        newWait->next = nullptr;
        if (waitRear == nullptr) {
            waitFront = waitRear = newWait;
        } else {
            waitRear->next = newWait;
            waitRear = newWait;
        }
        string action = "Added " + customerName + " to waiting queue for " + movieName;
        pushBookingHistory(action);
        cout << "No seats available. " << customerName << " added to waiting queue for " << movieName << "." << endl;
    }

    // Cancel a booking
    void cancelBooking(int seatNumber) {
        // Find the seat
        SeatNode* current = seatHead;
        while (current != nullptr && current->seatNumber != seatNumber) {
            current = current->next;
        }

        if (current == nullptr || !current->isBooked) {
            cout << "Seat " << seatNumber << " is not booked or does not exist." << endl;
            return;
        }

        // Free the seat
        string customerName = current->customerName;
        string paymentMethod = current->paymentMethod;
        string movieName = current->movieName;
        current->isBooked = false;
        current->customerName = "";
        current->paymentMethod = "";
        current->movieName = "";
        string action = "Cancelled booking for seat " + to_string(seatNumber) + " by " + 
                        customerName + " for " + movieName + " (Paid via " + paymentMethod + ")";
        pushBookingHistory(action);
        cout << "Booking for seat " << seatNumber << " by " << customerName << " for " 
             << movieName << " cancelled." << endl;

        // Add freed seat back to seat queue
        SeatQueueNode* newQueueNode = new SeatQueueNode;
        newQueueNode->seatNumber = seatNumber;
        newQueueNode->next = nullptr;
        if (seatQueueRear == nullptr) {
            seatQueueFront = seatQueueRear = newQueueNode;
        } else {
            seatQueueRear->next = newQueueNode;
            seatQueueRear = newQueueNode;
        }

        // Check waiting queue and assign seat to first customer
        if (waitFront != nullptr) {
            if (seatQueueFront != nullptr) {
                // Get seat number from front of queue
                int assignSeatNumber = seatQueueFront->seatNumber;
                SeatQueueNode* temp = seatQueueFront;
                seatQueueFront = seatQueueFront->next;
                if (seatQueueFront == nullptr) seatQueueRear = nullptr;
                delete temp;

                // Find the seat in the linked list
                SeatNode* assignSeat = seatHead;
                while (assignSeat != nullptr && assignSeat->seatNumber != assignSeatNumber) {
                    assignSeat = assignSeat->next;
                }
                if (assignSeat != nullptr && !assignSeat->isBooked) {
                    WaitNode* firstInQueue = waitFront;
                    assignSeat->isBooked = true;
                    assignSeat->customerName = firstInQueue->customerName;
                    assignSeat->movieName = firstInQueue->movieName;
                    assignSeat->paymentMethod = "Telebirr"; // Default to Telebirr for simplicity
                    string assignAction = "Assigned seat " + to_string(assignSeat->seatNumber) + " to " + 
                                         firstInQueue->customerName + " for " + firstInQueue->movieName + 
                                         " from waiting queue via Telebirr";
                    pushBookingHistory(assignAction);
                    cout << "Seat " << assignSeat->seatNumber << " assigned to " << firstInQueue->customerName 
                         << " for " << firstInQueue->movieName << " from waiting queue via Telebirr." << endl;

                    // Remove from waiting queue
                    waitFront = waitFront->next;
                    if (waitFront == nullptr) waitRear = nullptr;
                    delete firstInQueue;
                }
            }
        }
    }

private:
    // Push action to booking history stack
    void pushBookingHistory(string action) {
        BookingNode* newBooking = new BookingNode;
        newBooking->action = action;
        newBooking->next = bookingHistory;
        bookingHistory = newBooking;
    }
};

// Function to display user menu
void displayUserMenu() {
    cout << "\n=== User Menu ===\n";
    cout << "1. Display Seat Status\n";
    cout << "2. Book Ticket\n";
    cout << "3. Display Waiting Queue\n";
    cout << "4. Display Booking History\n";
    cout << "5. Display Available Movies\n";
    cout << "6. Exit\n";
}

// Function to display admin menu
void displayAdminMenu() {
    cout << "\n=== Admin Menu ===\n";
    cout << "1. Display Seat Status\n";
    cout << "2. Book Ticket\n";
    cout << "3. Cancel Booking\n";
    cout << "4. Display Waiting Queue\n";
    cout << "5. Display Booking History\n";
    cout << "6. Display Available Movies\n";
    cout << "7. Add Customer to Front of Waiting Queue\n";
    cout << "8. Add Customer to Middle of Waiting Queue\n";
    cout << "9. Add Customer to End of Waiting Queue\n";
    cout << "10. Delete Customer from Front of Waiting Queue\n";
    cout << "11. Delete Customer from Middle of Waiting Queue\n";
    cout << "12. Delete Customer from End of Waiting Queue\n";
    cout << "13. Exit\n";
}

// Main function with menu-driven interface
int main() {
    int totalSeats = 10; // Number of seats in theater
    TicketBookingSystem system(totalSeats);
    int choice, role, seatNumber, movieChoice;
    string customerName, movieName, password;
    const string ADMIN_PASSWORD = "admin123"; // Hardcoded admin password
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;

    // Prompt for role selection
    cout << "\nWelcome to the Movie Ticket Booking System!\n";
    cout << "Are you an Admin or a User?\n";
    cout << "1. Admin\n2. User\nEnter choice (1-2): ";
    cin >> role;
    cin.ignore(); // Clear newline from input buffer

    if (role != 1 && role != 2) {
        cout << "Invalid choice. Exiting program.\n";
        return 0;
    }

    // Password authentication for admin
    if (role == 1) {
        while (attempts < MAX_ATTEMPTS) {
            cout << "Enter admin password: ";
            getline(cin, password);
            if (password == ADMIN_PASSWORD) {
                cout << "Access granted.\n";
                break;
            } else {
                attempts++;
                cout << "Incorrect password. " << (MAX_ATTEMPTS - attempts) << " attempts remaining.\n";
                if (attempts == MAX_ATTEMPTS) {
                    cout << "Too many incorrect attempts. Reverting to User mode.\n";
                    role = 2; // Revert to user mode after max attempts
                    break;
                }
            }
        }
    }

    while (true) {
        // Display appropriate menu based on role
        if (role == 2) {
            displayUserMenu();
        } else {
            displayAdminMenu();
        }
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Clear newline from input buffer

        if (role == 2) {
            // User menu options
            switch (choice) {
                case 1:
                    system.displaySeats();
                    break;
                case 2:
                    cout << "Enter customer name: ";
                    getline(cin, customerName);
                    system.bookTicket(customerName);
                    break;
                case 3:
                    system.displayWaitingQueue();
                    break;
                case 4:
                    system.displayBookingHistory();
                    break;
                case 5:
                    system.displayMovies();
                    break;
                case 6:
                    cout << "Exiting program.\n";
                    return 0;
                default:
                    cout << "Invalid choice. Try again.\n";
            }
        } else {
            // Admin menu options
            switch (choice) {
                case 1:
                    system.displaySeats();
                    break;
                case 2:
                    cout << "Enter customer name: ";
                    getline(cin, customerName);
                    system.bookTicket(customerName);
                    break;
                case 3:
                    cout << "Enter seat number to cancel (1-" << totalSeats << "): ";
                    cin >> seatNumber;
                    cin.ignore();
                    system.cancelBooking(seatNumber);
                    break;
                case 4:
                    system.displayWaitingQueue();
                    break;
                case 5:
                    system.displayBookingHistory();
                    break;
                case 6:
                    system.displayMovies();
                    break;
                case 7:
                    cout << "Enter customer name: ";
                    getline(cin, customerName);
                    cout << "\nSelect a movie:\n";
                    system.displayMovies();
                    cout << "Enter choice (1-2): ";
                    cin >> movieChoice;
                    cin.ignore();
                    if (movieChoice < 1 || movieChoice > 2) {
                        cout << "Invalid movie choice.\n";
                        break;
                    }
                    movieName = (movieChoice == 1) ? "Titanic" : "Avengers";
                    system.addToFront(customerName, movieName);
                    break;
                case 8:
                    cout << "Enter customer name: ";
                    getline(cin, customerName);
                    cout << "\nSelect a movie:\n";
                    system.displayMovies();
                    cout << "Enter choice (1-2): ";
                    cin >> movieChoice;
                    cin.ignore();
                    if (movieChoice < 1 || movieChoice > 2) {
                        cout << "Incorrect movie choice.\n";
                        break;
                    }
                    movieName = (movieChoice == 1) ? "Titanic" : "Avengers";
                    system.addToMiddle(customerName, movieName);
                    break;
                case 9:
                    cout << "Enter customer name: ";
                    getline(cin, customerName);
                    cout << "\nSelect a movie:\n";
                    system.displayMovies();
                    cout << "Enter choice (1-2): ";
                    cin >> movieChoice;
                    cin.ignore();
                    if (movieChoice < 1 || movieChoice > 2) {
                        cout << "Invalid movie choice.\n";
                        break;
                    }
                    movieName = (movieChoice == 1) ? "Titanic" : "Avengers";
                    system.addToEnd(customerName, movieName);
                    break;
                case 10:
                    system.deleteFromFront();
                    break;
                case 11:
                    cout << "Enter customer name to delete from waiting queue: ";
                    getline(cin, customerName);
                    system.deleteFromMiddle(customerName);
                    break;
                case 12:
                    system.deleteFromEnd();
                    break;
                case 13:
                    cout << "Exiting program.\n";
                    return 0;
                default:
                    cout << "Invalid choice. Try again.\n";
            }
        }
    }

    return 0;
}