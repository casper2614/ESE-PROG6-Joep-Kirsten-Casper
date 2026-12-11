#ifndef THERMOMETER_H_
#define THERMOMETER_H_

// What should the thermometer do?
class Thermometer {
public:
    Thermometer();

    [[nodiscard("Reading temperature without using the value is likely a bug")]]
    float readTempC() const;

    ~Thermometer();

private:
};

#endif // THERMOMETER_H_