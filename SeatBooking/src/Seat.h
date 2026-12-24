#pragma once
#include <string>
class Seat {
private:
    int row;
    int col;
    bool booked;
    std::string guest;
public:
    Seat(int r = 0, int c = 0);
    bool reserve(const std::string& guest);
    bool cancel(const std::string& guest);
    bool isBooked() const;
    int getRow() const;
    int getCol() const;
    const std::string& getGuest() const;
    void print() const;
};
