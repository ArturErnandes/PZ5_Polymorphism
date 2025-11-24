#ifndef PROG_H
#define PROG_H
#include <cstddef>
#include <string>

class dynamic {
protected:
    int* arr;
    size_t n;
public:
    dynamic(size_t len);
    dynamic(const dynamic& other);
    ~dynamic();
    void show() const;
    void setAt(size_t idx, int val);
    int getAt(size_t idx) const;
    void pushBack(int val);
    dynamic addWith(const dynamic& other) const;
    dynamic subWith(const dynamic& other) const;
};

class ArrTxt : public dynamic {
public:
    ArrTxt(size_t len);
    ArrTxt(const dynamic& other);
    void save() const;
};

class ArrCSV : public dynamic {
public:
    ArrCSV(size_t len);
    ArrCSV(const dynamic& other);
    void save() const;
};

std::string now();

#endif