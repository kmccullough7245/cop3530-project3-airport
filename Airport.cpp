#include "Airport.hpp"

Airport::Airport(const std::string& code,
                 const std::string& city,
                 const std::string& state)
    : code(code), city(city), state(state) {
}

std::string Airport::getCode() const {
    return code;
}

std::string Airport::getCity() const {
    return city;
}

std::string Airport::getState() const {
    return state;
}
