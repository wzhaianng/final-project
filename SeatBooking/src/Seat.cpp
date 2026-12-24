#include "Seat.h"
#include <iostream>
Seat::Seat(int r, int c) : row(r), col(c), booked(false), guest("") {
}
bool Seat::reserve(const std::string& guest) {
    if (booked || guest.empty()) {
        return false;
    }
    booked = true;
    this->guest = guest;         
    return true;
}
bool Seat::cancel(const std::string& guest) {
    if (!booked || this->guest != guest) {
        return false;
    }
    booked = false;
    this->guest = "";
    return true;
}
bool Seat::isBooked() const {
    return booked;
}
int Seat::getRow() const {
    return row;
}
int Seat::getCol() const {
    return col;
}
const std::string& Seat::getGuest() const {
    return guest;
}
void Seat::print() const {
    std::cout << "  seat (" << row << ", " << col << "): ";
    if (booked) {
        std::cout << "booked by " << guest << '\n';
    } else {
        std::cout << "available\n";
    }
}