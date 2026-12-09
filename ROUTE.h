#ifndef ROUTE_H
#define ROUTE_H

#include <iosfwd>
#include <string>

class ROUTE {
private:
    std::string startPoint_;
    std::string endPoint_;
    int routeNumber_;

public:
    ROUTE();
    ROUTE(const std::string& startPoint,
          const std::string& endPoint,
          int routeNumber);
    ROUTE(const ROUTE& other);
    ~ROUTE();

    ROUTE& operator=(const ROUTE& other);

    const std::string& getStartPoint() const noexcept;
    const std::string& getEndPoint() const noexcept;
    int getRouteNumber() const noexcept;

    void setStartPoint(const std::string& startPoint);
    void setEndPoint(const std::string& endPoint);
    void setRouteNumber(int routeNumber);

    bool operator<(const ROUTE& other) const noexcept;

    friend std::istream& operator>>(std::istream& in, ROUTE& route);
    friend std::ostream& operator<<(std::ostream& out, const ROUTE& route);
};

#endif
