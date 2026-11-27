#ifndef AIRPORT_HPP
#define AIRPORT_HPP

#include <string>

class Airport {
private:
    std::string code;
    std::string city;
    std::string state;

public:
    Airport(const std::string& code,
            const std::string& city,
            const std::string& state);

    std::string getCode() const;
    std::string getCity() const;
    std::string getState() const;
};

#endif
