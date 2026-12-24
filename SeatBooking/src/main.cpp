#include <iostream>
#include <stdexcept>
#include <string>
#include "SeatChart.h"
namespace {
    bool readRowCol(int& row, int& col) {
        if (!(std::cin >> row >> col)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return false;
        }
        std::cin.ignore(10000, '\n');   
        return true;
    }
    void printMenu() {
        std::cout << "\n===== Seat Booking System =====\n"
                  << "1. Create a new seating chart\n"
                  << "2. Load a seating chart from file\n"
                  << "3. Show chart, statistics and available seats\n"
                  << "4. Book a seat\n"
                  << "5. Cancel a booking\n"
                  << "6. Save the seating chart to file\n"
                  << "0. Exit\n"
                  << "Choice: ";
    }
} 
int main() {
    SeatChart* chart = nullptr;      
    bool running = true;
    while (running) {
        printMenu();
        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cerr << "Error: please enter a number.\n";
            continue;
        }
        std::cin.ignore(10000, '\n');   
        switch (choice) {
            case 1: {
                int r = 0;
                int c = 0;
                std::cout << "Number of rows and columns: ";
                if (!readRowCol(r, c)) {
                    std::cerr << "Error: invalid size input.\n";
                    break;
                }
                try {
                    SeatChart* fresh = new SeatChart(r, c);
                    delete chart;
                    chart = fresh;
                    std::cout << "Created a " << r << " x " << c << " seating chart.\n";
                } catch (const std::exception& e) {
                    std::cerr << "Error: " << e.what() << ".\n";
                }
                break;
            }
            case 2: {
                std::string filename;
                std::cout << "File name: ";
                std::getline(std::cin, filename);
                SeatChart* loaded = SeatChart::load(filename);
                if (loaded == nullptr) {
                    std::cerr << "Error: cannot load '" << filename << "'.\n";
                } else {
                    delete chart;
                    chart = loaded;
                    std::cout << "Loaded the seating chart from '" << filename << "'.\n";
                }
                break;
            }
            case 3: {
                if (chart == nullptr) {
                    std::cerr << "Error: no seating chart. Create or load one first.\n";
                    break;
                }
                chart->printChart();
                chart->printStatistics();
                chart->printAvailableSeats();
                chart->printBookings();
                break;
            }
            case 4: {
                if (chart == nullptr) {
                    std::cerr << "Error: no seating chart. Create or load one first.\n";
                    break;
                }
                int row = 0;
                int col = 0;
                std::cout << "Row and column: ";
                if (!readRowCol(row, col)) {
                    std::cerr << "Error: invalid seat input.\n";
                    break;
                }
                std::string guest;
                std::cout << "Guest name: ";
                std::getline(std::cin, guest);
                if (guest.empty()) {
                    std::cerr << "Error: guest name cannot be empty.\n";
                    break;
                }
                chart->book(row, col, guest);
                break;
            }
            case 5: {
                if (chart == nullptr) {
                    std::cerr << "Error: no seating chart. Create or load one first.\n";
                    break;
                }
                int row = 0;
                int col = 0;
                std::cout << "Row and column: ";
                if (!readRowCol(row, col)) {
                    std::cerr << "Error: invalid seat input.\n";
                    break;
                }
                std::string guest;
                std::cout << "Guest name: ";
                std::getline(std::cin, guest);
                if (guest.empty()) {
                    std::cerr << "Error: guest name cannot be empty.\n";
                    break;
                }
                chart->cancel(row, col, guest);
                break;
            }
            case 6: {
                if (chart == nullptr) {
                    std::cerr << "Error: no seating chart. Create or load one first.\n";
                    break;
                }
                std::string filename;
                std::cout << "File name: ";
                std::getline(std::cin, filename);
                if (chart->save(filename)) {
                    std::cout << "Saved the seating chart to '" << filename << "'.\n";
                } else {
                    std::cerr << "Error: cannot save '" << filename << "'.\n";
                }
                break;
            }
            case 0:
                running = false;
                break;
            default:
                std::cerr << "Error: unknown choice.\n";
                break;
        }
    }
    delete chart;
    chart = nullptr;
    std::cout << "Goodbye.\n";
    return 0;
}