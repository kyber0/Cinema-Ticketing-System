#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
#include <windows.h>

using namespace std;

class Movie {
    public:
        string name;
        string date;
        string time;
        float price;
        float totsales = 0;
        int totquantity = 0;
        vector<vector<char>> seats;

    Movie(): seats(5, vector<char>(5, 'O')){}
};

class Ticket {
    public:
        string movieName;
        int quantity;
        float totalPrice;
};

vector<Movie> movies;
const string user = "admin";
const string pass = "admin";

bool login();
void mainMenu();
void showMovies();
void addMovie();
void editMovie();
void deleteMovie();
void displaySeats(Movie &m);
void showSeats();
void purchaseTicket();
void checksales();
void saveMovies();
void loadMovies();
void trans();

int main() {
    bool loop;
    loadMovies();
    do{
        loop = login();
        if (!loop){
            cout << "Access Denied! Try Again...\n";
        }
    }while(!loop);
    trans();
    mainMenu();
    return 0;
}

bool login() {
    string username, password;
    cout << "Admin Login\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;
    return (username == user && password == pass);
}


void mainMenu(){
    char option;
    do{
        cout << "WELCOME TO CINEMAX!\n"
             << "A. SHOW MOVIES\n"
             << "B. PURCHASE TICKET\n"
             << "C. CHECK SALES\n"
             << "D. EXIT\nEnter choice: ";
        cin  >> option;
        switch(option){
            case 'a':
            case 'A':
                {
                    do{
                        trans();
                        showMovies();
                        cout << "\nA. ADD MOVIES\n"
                             << "B. EDIT MOVIE\n"
                             << "C. DELETE MOVIE\n"
                             << "X. EXIT\nEnter choice: ";
                        cin  >> option;
                        if(option == 'a' || option == 'A'){
                            addMovie();
                        }else if(option == 'b' || option == 'B'){
                            editMovie();
                        }else if(option == 'c' || option == 'C'){
                            deleteMovie();
                        }else if(option == 'x' || option == 'X'){
                            cout << "Exiting....\n";
                            break;
                        }else{
                            cout << "Invalid Input! TRY AGAIN.\n";
                        }
                    }while (option != 'x' && option != 'X');
                    trans();
                    break;
                }
            case 'b':
            case 'B':
                {
                    trans();
                    do{
                        purchaseTicket();
                        do{
                            cout << "A. PURCHASE AGAIN\n"
                                 << "X. EXIT\nEnter choice: ";
                            cin  >> option;
                           if(option == 'a' || option == 'A'){
                                break;
                            }else if(option == 'x' || option == 'X'){
                                cout << "Exiting....\n";
                                break;
                            }else{
                                cout << "Invalid Input! TRY AGAIN.\n";
                            }
                        }while (option != 'x' && option != 'X');
                        trans();
                    }while (option != 'x' && option != 'X');
                    break;
                }
            case 'c':
            case 'C':
                {
                    trans();
                    checksales();
                    do{
                        cout << "X. EXIT\nEnter choice: ";
                        cin  >> option;
                        if(option == 'x' || option == 'X'){
                            cout << "Exiting....\n";
                            break;
                        }else{
                            cout << "Invalid Input! TRY AGAIN.\n";
                        }
                    }while (option != 'x' && option != 'X');
                    trans();
                    break;
                }

            case 'd':
            case 'D':
                {
                    cout << "Exiting....\n";
                    trans();
                    break;
                }

            default:
                {
                    cout << "Invalid Input! TRY AGAIN.\n";
                    trans();
                }
        }
    } while (option != 'd' && option != 'D');
}

void showMovies() {
    if (movies.empty()) {
        cout << "No movies available.\n";
        return;
    }
    cout << "Available Movies:\n";
    cout << setw(23) << "Name" << setw(10) << "Price" << setw(13) << "Date" << setw(12) << "Time\n";
    cout << "----------------------------------------------------------\n";
    for (size_t i = 0; i < movies.size(); ++i) {
        const Movie &m = movies[i];
        cout << i + 1 << ". " << setw(20) << m.name << setw(10) << m.price
             << setw(13) << m.date << setw(11) << m.time << "\n";
    }
    cout << "----------------------------------------------------------\n";
}

void addMovie() {
    Movie m;
    cout << "Enter movie name: ";
    cin.ignore();
    getline(cin, m.name);
    cout << "Enter price: ";
    cin >> m.price;
    cout << "Enter show date (YYYY-MM-DD): ";
    cin >> m.date;
    cout << "Enter show time (HH:MM): ";
    cin >> m.time;
    movies.push_back(m);
    saveMovies();
    cout << "Movie added successfully!\n";
}

void editMovie() {
    int choice;
    showMovies();
    if (movies.empty()) return;
    cout << "Enter movie number to edit: ";
    cin >> choice;
    if (choice < 1 || choice > movies.size()) {
        cout << "Invalid choice!\n";
        return;
    }
    Movie &m = movies[choice - 1];
    cout << "Editing: " << m.name << "\n";
    cout << "Enter new name: ";
    cin >> m.name;
    cout << "Enter new price: ";
    cin >> m.price;
    cout << "Enter new show date: ";
    cin >> m.date;
    cout << "Enter new show time: ";
    cin >> m.time;
    cout << "Movie updated successfully!\n";
    saveMovies();
}

void deleteMovie() {
    int choice;
    showMovies();
    if (movies.empty()) return;
    cout << "Enter movie number to delete: ";
    cin >> choice;
    if (choice < 1 || choice > movies.size()) {
        cout << "Invalid choice!\n";
        return;
    }
    movies.erase(movies.begin() + (choice - 1));
    saveMovies();
    cout << "Movie deleted successfully!\n";
}

void purchaseTicket() {
    int choice, quantity;
    showMovies();
    if (movies.empty()) return;
    cout << "\nEnter the movie number to book: ";
    cin >> choice;

    if (choice < 1 || choice > movies.size()) {
        cout << "Invalid selection!\n";
        return;
    }
    Movie &selectedMovie = movies[choice - 1];
    displaySeats(selectedMovie);
    cout << "Enter number of tickets: ";
    cin >> quantity;

    for (int i = 0; i < quantity; i++) {
        int row, col;
        cout << "Enter seat row and column.\nRow and Column Number starts with 0.\n";
        cout << "Enter row: ";
        cin >> row;
        cout << "Enter column: ";
        cin >> col;
        if (row >= 0 && row < 5 && col >= 0 && col < 5 && selectedMovie.seats[row][col] == 'O') {
            selectedMovie.seats[row][col] = 'X';
        } else {
            cout << "Invalid or already booked seat! Try again.\n";
            i--;
        }
    }

    float totalPrice = selectedMovie.price * quantity;
    selectedMovie.totsales += totalPrice;
    selectedMovie.totquantity += quantity;
    Ticket t = {selectedMovie.name, quantity, totalPrice};
    trans();
    displaySeats(selectedMovie);
    cout << "\n=============== TICKET RECEIPT ===============\n";
    cout << setw(8) << " " << "Movie: " << selectedMovie.name << "\n";
    cout << setw(8) << " "  << "Show Date: " << selectedMovie.date << "\n";
    cout << setw(8) << " "  << "Show Time: " << selectedMovie.time << "\n";
    cout << setw(8) << " "  << "Tickets: " << quantity << "\n";
    cout << setw(8) << " "  << "Total Price: Php" << fixed << setprecision(2) << totalPrice << "\n";
    cout << "==============================================\n";
}

void displaySeats(Movie &m) {
    cout << "Seating Chart ([O] - Available, [X] - Booked):\n\n";
    for(int i = 0; i < m.seats.size(); i++) {
        for(int j = 0; j < m.seats[i].size(); j++) {
            if(m.seats[i][j] == 'O') {
                cout << setw(8) << "[ O ]";
            } else {
                cout << setw(8) << "[ X ]";
            }
        }
        cout << "\n\n";
    }
}

void showSeats() {
    for (Movie &m : movies) {
        cout << "Movie: " << m.name << "\n";
        displaySeats(m);
    }
}

void checksales(){
    for (Movie &m : movies) {
        cout << "Movie: " << m.name << "\n";
        cout << "Price: " << m.price << "\n";
        cout << "Ticket Total: " << m.totquantity << "\n";
        cout << "Total Sales: " << m.totsales << "\n\n";
    }
}

// Save Movies to File
void saveMovies() {
    ofstream file("movies.txt");
    for (const auto &m : movies) {
        file << m.name << "\n" << m.price << "\n" << m.date << "\n" << m.time << "\n" << m.totsales << "\n" << m.totquantity << "\n";
    }
    file.close();
}

void loadMovies() {
    ifstream file("movies.txt");
    movies.clear();
    Movie m;

    while (file >> ws && getline(file, m.name)) {
        file >> m.price >> m.date >> m.time >> m.totsales >> m.totquantity;

        movies.push_back(m);
    }
    file.close();
}

void trans(){
    Sleep(1100);
    system("cls");
}
