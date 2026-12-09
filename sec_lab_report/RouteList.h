#ifndef ROUTE_LIST_H
#define ROUTE_LIST_H

#include "ROUTE.h"

class RouteList {
private:
    ROUTE** routes_;
    int size_;
    int capacity_;

    void ensureCapacity();
    void checkPosition(int position, bool allowEndPosition) const;

public:
    RouteList();
    explicit RouteList(int initialCapacity);
    RouteList(const RouteList& other);
    ~RouteList();

    RouteList& operator=(const RouteList& other);

    int getSize() const noexcept;
    int getCapacity() const noexcept;

    ROUTE& operator[](int index);
    const ROUTE& operator[](int index) const;

    void addAt(const ROUTE& route, int position);
    void removeAt(int position);
    void sortByNumber();
};

#endif
