#pragma once
#include <string>
#include "Seat.h"
class SeatChart {
private:
    int rows;
    int cols;
    Seat* seats;                
    SeatChart(const SeatChart&) = delete;
    SeatChart& operator=(const SeatChart&) = delete;
    int indexOf(int row, int col) const;  
public:
    SeatChart(int rows, int cols);
    ~SeatChart();               
    int getRows() const;
    int getCols() const;
    Seat* findSeat(int row, int col);
    bool book(int row, int col, const std::string& guest);
    bool cancel(int row, int col, const std::string& guest);
    int totalSeats() const;
    int bookedSeats() const;
    int availableSeats() const;
    double occupancy() const;
    void printChart() const;
    void printStatistics() const;
    void printAvailableSeats() const;
    void printBookings() const;
    bool save(const std::string& filename) const;
    static SeatChart* load(const std::string& filename);   
};
