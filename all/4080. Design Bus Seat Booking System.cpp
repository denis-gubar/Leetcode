class BusBooking {
public:
    int N;
    vector<vector<bool>> booked;
    list<pair<int, int>> bookings;
    unordered_map<int, list<pair<int, int>>::iterator> pos;
    int totalTime;
    int bookedCount;

    BusBooking(int n) : N(n), booked(n + 1, vector<bool>(4, false)), totalTime(0), bookedCount(0) {}
    
    void toggle(string seat) {
        char const letter = seat[0];
        int const row = stoi(seat.substr(1));
        int col = letter - 'A';
        if (!booked[row][col]) {
            int cost = 1;
            if (col == 0 && booked[row][1])
                cost = 3; // A adjacent to B
            if (col == 3 && booked[row][2]) 
                cost = 3; // D adjacent to C
            booked[row][col] = true;
            int seat_id = row * 4 + col;
            bookings.push_back({ seat_id, cost });
            pos[seat_id] = prev(bookings.end());
            totalTime += cost;
            ++bookedCount;
        }
        else {
            // Free the seat � remove its fixed cost from total
            booked[row][col] = false;
            --bookedCount;
            int seat_id = row * 4 + col;
            auto it = pos[seat_id];
            totalTime -= it->second;
            bookings.erase(it);
            pos.erase(seat_id);
        }
    }
    
    int getTotalTime() {
        return totalTime;
    }
    
    int getMinTime() {
        return bookedCount;
    }
};

/**
 * Your BusBooking object will be instantiated and called as such:
 * BusBooking* obj = new BusBooking(n);
 * obj->toggle(seat);
 * int param_2 = obj->getTotalTime();
 * int param_3 = obj->getMinTime();
 */
