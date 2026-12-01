# Assignment 8: The Adapter Design Pattern

A small C++ program that shows the Adapter pattern, and its class diagram.

A weather station (`WeatherStation`, the client) reads temperatures in Celsius from
sensors that implement `TemperatureSensor` (the target interface). `AmericanThermometer`
comes from another library and cannot be changed: it reports Fahrenheit and has different
method names. `ThermometerAdapter` implements `TemperatureSensor`, holds an
`AmericanThermometer` and translates `readCelsius()` into `getFahrenheit()` plus the
conversion. Neither the station nor the thermometer had to change.

| Role in the pattern | Class |
|---------------------|-------|
| Target  | `TemperatureSensor` |
| Adaptee | `AmericanThermometer` |
| Adapter | `ThermometerAdapter` |
| Client  | `WeatherStation` |

![Class diagram](class-diagram.png)

## Build and run

```bash
clang++ -std=c++17 adapter.cpp -o adapter
./adapter
```

```
Thermometer alone says: 77 F
--- Weather station report ---
Celsius sensor: 22.5 C
American thermometer US-TH-200 (via adapter): 25.0 C
```

The submitted document (Turkish) is `Odev8_Adaptor_2304040472.pdf`.
