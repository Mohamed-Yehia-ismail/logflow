#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

// ===================== Target =====================
// The interface that our program (the client) knows and expects.
// Every sensor must give its temperature in Celsius.
class TemperatureSensor {
public:
    virtual ~TemperatureSensor() = default;
    virtual std::string getName() const = 0;
    virtual double readCelsius() const = 0;
};


// ===================== CelsiusSensor =====================
// A normal sensor that already fits the interface, no adapter needed.
class CelsiusSensor : public TemperatureSensor {
public:
    explicit CelsiusSensor(double value) : celsius(value) {}

    std::string getName() const override {
        return "Celsius sensor";
    }

    double readCelsius() const override {
        return celsius;
    }

private:
    double celsius;
};


// ===================== Adaptee =====================
// A ready class from another library that we cannot change.
// It measures in Fahrenheit and its methods have different names,
// so it does NOT fit the TemperatureSensor interface.
class AmericanThermometer {
public:
    explicit AmericanThermometer(float value) : fahrenheit(value) {}

    float getFahrenheit() const {
        return fahrenheit;
    }

    std::string getModelCode() const {
        return "US-TH-200";
    }

private:
    float fahrenheit;
};


// ===================== Adapter =====================
// Implements the interface the client wants (TemperatureSensor)
// and inside it uses the old class (AmericanThermometer).
// It translates the calls: readCelsius() -> getFahrenheit() + conversion.
class ThermometerAdapter : public TemperatureSensor {
public:
    explicit ThermometerAdapter(const AmericanThermometer& t) : thermometer(t) {}

    std::string getName() const override {
        return "American thermometer " + thermometer.getModelCode() + " (via adapter)";
    }

    double readCelsius() const override {
        return (thermometer.getFahrenheit() - 32.0) * 5.0 / 9.0;
    }

private:
    const AmericanThermometer& thermometer;   // the adaptee
};


// ===================== Client =====================
// The weather station only knows TemperatureSensor.
// It does not know that an AmericanThermometer exists.
class WeatherStation {
public:
    void addSensor(const TemperatureSensor* sensor) {
        sensors.push_back(sensor);
    }

    void printReport() const {
        std::cout << "--- Weather station report ---" << std::endl;
        for (const TemperatureSensor* sensor : sensors) {
            std::cout << sensor->getName() << ": "
                      << std::fixed << std::setprecision(1)
                      << sensor->readCelsius() << " C" << std::endl;
        }
    }

private:
    std::vector<const TemperatureSensor*> sensors;
};


int main() {
    CelsiusSensor livingRoom(22.5);
    AmericanThermometer garden(77.0f);

    // Without the adapter the station cannot use the thermometer:
    //   station.addSensor(&garden);   // compile error: wrong type
    std::cout << "Thermometer alone says: " << garden.getFahrenheit() << " F" << std::endl;

    ThermometerAdapter gardenAdapter(garden);

    WeatherStation station;
    station.addSensor(&livingRoom);
    station.addSensor(&gardenAdapter);
    station.printReport();

    return 0;
}
