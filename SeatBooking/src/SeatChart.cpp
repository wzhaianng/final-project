#include "SeatChart.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
namespace {
    const int MAX_ROWS = 50;
    const int MAX_COLS = 50;
}
SeatChart::SeatChart(int rows, int cols) : rows(rows), cols(cols), seats(nullptr) {
    if (rows <= 0 || cols <= 0 || rows > MAX_ROWS || cols > MAX_COLS) {
        throw std::invalid_argument("rows and columns must be between 1 and 50");
    }
    seats = new Seat[rows * cols];    
    for (int r = 1; r <= rows; ++r) {
        for (int c = 1; c <= cols; ++c) {
            seats[(r - 1) * cols + (c - 1)] = Seat(r, c);  
        }
    }
}
SeatChart::~SeatChart() {
    delete[] seats;
    seats = nullptr;
}
int SeatChart::getRows() const {
    return rows;
}
int SeatChart::getCols() const {
    return cols;
}
int SeatChart::indexOf(int row, int col) const {
    if (row < 1 || row > rows || col < 1 || col > cols) {
        return -1;
    }
    return (row - 1) * cols + (col - 1);   
}
Seat* SeatChart::findSeat(int row, int col) {
    int i = indexOf(row, col);
    if (i < 0) {
        return nullptr;
    }
    return &seats[i];
}
bool SeatChart::book(int row, int col, const std::string& guest) {
    Seat* seat = findSeat(row, col);
    if (seat == nullptr) {
        std::cerr << "Error: seat (" << row << ", " << col << ") is out of range.\n";
        return false;
    }
    if (seat->isBooked()) {
        std::cerr << "Error: seat (" << row << ", " << col
                  << ") is already booked by " << seat->getGuest() << ".\n";
        return false;
    }
    if (guest.empty()) {
        std::cerr << "Error: guest name cannot be empty.\n";
        return false;
    }
    if (!seat->reserve(guest)) {
        std::cerr << "Error: booking failed.\n";
        return false;
    }
    std::cout << "Booked seat (" << row << ", " << col << ") for " << guest << ".\n";
    return true;
}
bool SeatChart::cancel(int row, int col, const std::string& guest) {
    Seat* seat = findSeat(row, col);
    if (seat == nullptr) {
        std::cerr << "Error: seat (" << row << ", " << col << ") is out of range.\n";
        return false;
    }
    if (!seat->isBooked()) {
        std::cerr << "Error: seat (" << row << ", " << col << ") is not booked.\n";
        return false;
    }
    if (seat->getGuest() != guest) {
        std::cerr << "Error: seat (" << row << ", " << col << ") is booked by "
                  << seat->getGuest() << ", not " << guest << ".\n";
        return false;
    }
    seat->cancel(guest);
    std::cout << "Cancelled the booking of seat (" << row << ", " << col
              << ") for " << guest << ".\n";
    return true;
}
int SeatChart::totalSeats() const {
    return rows * cols;
}
int SeatChart::bookedSeats() const {
    int count = 0;
    for (int i = 0; i < rows * cols; ++i) {
        if (seats[i].isBooked()) {
            ++count;
        }
    }
    return count;
}
int SeatChart::availableSeats() const {
    return totalSeats() - bookedSeats();
}
double SeatChart::occupancy() const {
    return static_cast<double>(bookedSeats()) / totalSeats();
}
void SeatChart::printChart() const {
    std::cout << "\nSeat chart (" << rows << " x " << cols
              << ")   [ . = available, X = booked ]\n";
    std::cout << "    ";
    for (int c = 1; c <= cols; ++c) {
        std::cout << std::setw(3) << c;
    }
    std::cout << '\n';
    for (int r = 1; r <= rows; ++r) {
        std::cout << std::setw(3) << r << ' ';
        for (int c = 1; c <= cols; ++c) {
            const Seat& seat = seats[(r - 1) * cols + (c - 1)];
            std::cout << std::setw(3) << (seat.isBooked() ? 'X' : '.');
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}
void SeatChart::printStatistics() const {
    int total = totalSeats();
    int booked = bookedSeats();
    std::cout << "Total seats    : " << total << '\n';
    std::cout << "Booked seats   : " << booked << '\n';
    std::cout << "Available seats: " << total - booked << '\n';
    std::cout << "Occupancy      : " << std::fixed << std::setprecision(2)
              << occupancy() * 100.0 << "%\n";
}
void SeatChart::printAvailableSeats() const {
    std::cout << "Available seats:\n";
    for (int r = 1; r <= rows; ++r) {
        std::cout << "  row " << std::setw(2) << r << ":";
        bool any = false;
        for (int c = 1; c <= cols; ++c) {
            const Seat& seat = seats[(r - 1) * cols + (c - 1)];
            if (!seat.isBooked()) {
                std::cout << ' ' << c;
                any = true;
            }
        }
        if (!any) {
            std::cout << " (none)";
        }
        std::cout << '\n';
    }
}
void SeatChart::printBookings() const {
    std::cout << "Current bookings:\n";
    bool any = false;
    for (int i = 0; i < rows * cols; ++i) {
        if (seats[i].isBooked()) {
            seats[i].print();
            any = true;
        }
    }
    if (!any) {
        std::cout << "  (none)\n";
    }
}
bool SeatChart::save(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        return false;
    }
    out << rows << ' ' << cols << '\n';
    for (int i = 0; i < rows * cols; ++i) {
        if (seats[i].isBooked()) {
            out << 1 << '\n' << seats[i].getGuest() << '\n';
        } else {
            out << 0 << '\n';
        }
    }
    if (!out) {
        return false;
    }
    return true;
}
SeatChart* SeatChart::load(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        return nullptr;
    }
    int r = 0;
    int c = 0;
    if (!(in >> r >> c)) {
        return nullptr;
    }
    SeatChart* chart = nullptr;
    try {
        chart = new SeatChart(r, c);
    } catch (const std::invalid_argument&) {
        return nullptr;
    }
    for (int i = 0; i < r * c; ++i) {
        int state = 0;
        if (!(in >> state) || (state != 0 && state != 1)) {
            delete chart;
            return nullptr;
        }
        std::string rest;
        std::getline(in, rest);          
        if (state == 1) {
            std::string name;
            if (!std::getline(in, name)) {
                delete chart;
                return nullptr;
            }
            if (!name.empty() && name[name.size() - 1] == '\r') {
                name.erase(name.size() - 1);
            }
            if (name.empty() || !chart->seats[i].reserve(name)) {
                delete chart;
                return nullptr;
            }
        }
    }
    return chart;
}