#include "crow.h" // Pastikan kau dah install Crow framework
#include <vector>
#include <string>

using namespace std;

// Guna Struct supaya kod lebih "Pro" & senang urus
struct Bus {
    int id;
    string busName;
    string destination;
    string time;
    double price;
    int available;
    bool seats[20] = {false};
};

// Data Global (Simulasi Database dalam RAM)
vector<Bus> buses;

void initData() {
    if(buses.empty()) {
        buses.push_back({1, "Ekspres Perdana", "Kuala Lumpur", "10:00 AM", 45.0, 20});
        buses.push_back({2, "Sani Express", "Pulau Pinang", "02:00 PM", 38.0, 20});
        buses.push_back({3, "Transnasional", "Johor Bahru", "09:00 PM", 35.0, 20});
    }
}

int main() {
    crow::SimpleApp app;
    initData();

    // 1. Route untuk paparkan Homepage (HTML)
    CROW_ROUTE(app, "/")([](const crow::request& req, crow::response& res){
        res.set_static_file_info("templates/index.html");
        res.end();
    });

    // 2. API untuk ambil senarai bas (JSON)
    CROW_ROUTE(app, "/api/buses")([](){
        crow::json::wvalue x;
        for (size_t i = 0; i < buses.size(); i++) {
            x[i]["id"] = buses[i].id;
            x[i]["name"] = buses[i].busName;
            x[i]["dest"] = buses[i].destination;
            x[i]["time"] = buses[i].time;
            x[i]["price"] = buses[i].price;
            x[i]["avail"] = buses[i].available;
        }
        return x;
    });

    // 3. API untuk Booking
    CROW_ROUTE(app, "/api/book/<int>/<int>")
    ([](int busId, int seatNum){
        for(auto& b : buses) {
            if(b.id == busId) {
                if(seatNum < 1 || seatNum > 20 || b.seats[seatNum-1]) {
                    return crow::response(400, "Seat tak sah atau dah penuh!");
                }
                b.seats[seatNum-1] = true;
                b.available--;
                return crow::response(200, "Berjaya tempah seat " + to_string(seatNum));
            }
        }
        return crow::response(404, "Bas tak jumpa!");
    });

    app.port(18080).multithreaded().run();
}