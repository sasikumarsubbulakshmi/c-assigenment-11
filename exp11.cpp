#include <iostream>

using namespace std;

// Unit definitions
struct Meter {
    static constexpr double factor = 1.0;
};

struct Kilometer {
    static constexpr double factor = 1000.0;
};

struct Centimeter {
    static constexpr double factor = 0.01;
};

// Template class for a type-safe quantity
template <typename Unit>
class Quantity {
private:
    double value;

public:
    constexpr explicit Quantity(double v)
        : value(v) {
    }

    constexpr double getValue() const {
        return value;
    }
};

// Template conversion function
template <typename ToUnit, typename FromUnit>
constexpr Quantity<ToUnit> convert(
    const Quantity<FromUnit>& quantity
) {
    // Convert the source unit to the base unit (meters).
    const double baseValue =
        quantity.getValue() * FromUnit::factor;

    // Convert the base unit to the target unit.
    const double convertedValue =
        baseValue / ToUnit::factor;

    return Quantity<ToUnit>(convertedValue);
}

int main() {
    // Create a quantity in meters.
    constexpr Quantity<Meter> distance(5000);

    // Compile-time conversions.
    constexpr auto km = convert<Kilometer>(distance);
    constexpr auto cm = convert<Centimeter>(distance);

    cout << "Distance in Meters: "
         << distance.getValue() << " m" << endl;

    cout << "Distance in Kilometers: "
         << km.getValue() << " km" << endl;

    cout << "Distance in Centimeters: "
         << cm.getValue() << " cm" << endl;

    return 0;
}
