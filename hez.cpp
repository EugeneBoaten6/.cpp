#include <iostream>
#include <vector>
#include <string>

// Abstract Base Class for Orbital Assets
class OrbitalAsset {
protected:
    std::string name;
    float x, y;
    int integrity;

public:
    OrbitalAsset(std::string n, float posX, float posY) 
        : name(n), x(posX), y(posY), integrity(100) {}

    virtual void update() = 0; // Pure virtual function
    
    void reportStatus() {
        std::cout << "[" << name << "] Position: (" << x << "," << y 
                  << ") Integrity: " << integrity << "%" << std::endl;
    }
};

// Derived Class: Defense Satellite
class DefenseSatellite : public OrbitalAsset {
private:
    int laserCharge;

public:
    DefenseSatellite(std::string n, float x, float y) 
        : OrbitalAsset(n, x, y), laserCharge(100) {}

    void update() override {
        if (laserCharge < 100) laserCharge += 5; // Recharge logic
        std::cout << name << " scanning sector... Charge: " << laserCharge << "%" << std::endl;
    }

    void fire() {
        if (laserCharge >= 20) {
            std::cout << ">> " << name << " firing interceptor laser!" << std::endl;
            laserCharge -= 20;
        }
    }
};

int main() {
    std::vector<DefenseSatellite> fleet;
    fleet.emplace_back("Global-Guard 1", 150.0f, 300.5f);
    fleet.emplace_back("Northrop-Prime", -45.2f, 12.8f);

    std::cout << "--- Initializing Aegis Orbit Command ---" << std::endl;

    // Basic Game Loop
    for (int turn = 1; turn <= 3; ++turn) {
        std::cout << "\nTurn " << turn << ":" << std::endl;
        for (auto& sat : fleet) {
            sat.update();
            sat.reportStatus();
        }
    }

    return 0;
}
