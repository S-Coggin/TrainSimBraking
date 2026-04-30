#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

struct TrainScenario {
    std::string name;
    double speedMph;
    double massKg;
    double brakeForceN;
    double frictionCoefficient;
    double gradePercent;
};

struct SimulationResult {
    double speedMps;
    double decelerationMps2;
    double stoppingTimeSec;
    double stoppingDistanceM;
    double safetyBufferM;
};

double mphToMetersPerSecond(double mph) {
    return mph * 0.44704;
}

// Positive grade = uphill, negative grade = downhill
double calculateGradeForce(double massKg, double gradePercent) {
    const double gravity = 9.81;
    double gradeDecimal = gradePercent / 100.0;
    return massKg * gravity * gradeDecimal;
}

SimulationResult runBrakingSimulation(const TrainScenario& scenario) {
    const double gravity = 9.81;
    double speedMps = mphToMetersPerSecond(scenario.speedMph);

    double frictionForce = scenario.massKg * gravity * scenario.frictionCoefficient;
    double gradeForce = calculateGradeForce(scenario.massKg, scenario.gradePercent);

    // Uphill grade assists braking; downhill grade reduces effective braking.
    double totalRetardingForce = scenario.brakeForceN + frictionForce + gradeForce;

    // Prevent invalid or unsafe divide-by-zero behavior.
    double deceleration = std::max(totalRetardingForce / scenario.massKg, 0.01);

    double stoppingTime = speedMps / deceleration;
    double stoppingDistance = (speedMps * speedMps) / (2.0 * deceleration);

    // Simple safety margin for training/planning discussion.
    double safetyBuffer = stoppingDistance * 1.30;

    return { speedMps, deceleration, stoppingTime, stoppingDistance, safetyBuffer };
}

void printScenarioResult(const TrainScenario& scenario, const SimulationResult& result) {
    std::cout << "\nRAIL BRAKING DISTANCE SIMULATOR\n";
    std::cout << "================================\n\n";

    std::cout << "Scenario: " << scenario.name << "\n\n";

    std::cout << "Inputs:\n";
    std::cout << "  Speed:               " << scenario.speedMph << " mph\n";
    std::cout << "  Mass:                " << scenario.massKg << " kg\n";
    std::cout << "  Brake Force:         " << scenario.brakeForceN << " N\n";
    std::cout << "  Friction Coefficient:" << scenario.frictionCoefficient << "\n";
    std::cout << "  Grade:               " << scenario.gradePercent << "%\n\n";

    std::cout << "\nSimulating braking physics under varying conditions...\n";

    std::cout << "Results:\n";
    std::cout << "------------------------------------------------\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Speed:               " << result.speedMps << " m/s\n";
    std::cout << "  Deceleration:        " << result.decelerationMps2 << " m/s^2\n";
    std::cout << "  Stopping Time:       " << result.stoppingTimeSec << " seconds\n";
    std::cout << "  Stopping Distance:   " << result.stoppingDistanceM << " meters\n";
    std::cout << "  Safety Buffer:       " << result.safetyBufferM << " meters\n";
    std::cout << "------------------------------------------------\n";
}

void printBar(double value, double scale = 10.0) {
    int barLength = static_cast<int>(value / scale);
    barLength = std::clamp(barLength, 1, 60);

    for (int i = 0; i < barLength; ++i) {
        std::cout << "#";
    }
}

void printScenarioComparison(const std::vector<TrainScenario>& scenarios) {
    std::cout << "\nSCENARIO COMPARISON\n";
    std::cout << "============================================================\n";
    std::cout << std::left
        << std::setw(18) << "Scenario"
        << std::setw(12) << "Speed"
        << std::setw(10) << "Grade"
        << std::setw(16) << "Stop Dist"
        << "Visual\n";
    std::cout << "------------------------------------------------------------\n";

    for (const auto& scenario : scenarios) {
        auto result = runBrakingSimulation(scenario);

        std::cout << std::left << std::setw(18) << scenario.name
            << std::setw(12) << (std::to_string(static_cast<int>(scenario.speedMph)) + " mph")
            << std::setw(10) << (std::to_string(static_cast<int>(scenario.gradePercent)) + "%")
            << std::setw(16) << (std::to_string(static_cast<int>(result.stoppingDistanceM)) + " m");

        printBar(result.stoppingDistanceM);
        std::cout << "\n";
    }

    std::cout << "============================================================\n";
}

int main() {
    TrainScenario baseline{
        "Baseline",
        45.0,
        180000.0,
        220000.0,
        0.18,
        0.0
    };

    auto baselineResult = runBrakingSimulation(baseline);
    printScenarioResult(baseline, baselineResult);

    std::vector<TrainScenario> scenarios = {
        { "Low Speed",       25.0, 180000.0, 220000.0, 0.18,  0.0 },
        { "Medium Speed",    35.0, 180000.0, 220000.0, 0.18,  0.0 },
        { "Baseline",        45.0, 180000.0, 220000.0, 0.18,  0.0 },
        { "Uphill Grade",    45.0, 180000.0, 220000.0, 0.18,  2.0 },
        { "Downhill Grade",  45.0, 180000.0, 220000.0, 0.18, -2.0 },
        { "High Speed",      55.0, 180000.0, 220000.0, 0.18, -2.0 }
    };

    printScenarioComparison(scenarios);

    std::cout << "\nNote: This is a simplified learning model, not a production railway simulator.\n";
    std::cout << "Future improvement: run multiple scenarios concurrently using std::thread.\n\n";

    return 0;
}