#include "prog.h"
#include <iostream>
#include <fstream>
#include <ctime>

dynamic::dynamic(size_t len) {
    if (len == 0) throw "Size must be more than '0'";
    n = len;
    arr = new int[n]();
}

dynamic::~dynamic() {
    delete[] arr;
}

void dynamic::show() const {
    std::cout << n << " lines of elements of the array:" << std::endl;
    for (size_t i = 0; i < n; i++) {
        std::cout << i << " - " << arr[i] << std::endl;
    }
}

void dynamic::setAt(size_t idx, int val) {
    if (idx >= n) throw "Index is out of range";
    if (val < -100 || val > 100) throw "Value must be from -100 to 100";
    arr[idx] = val;
}

int dynamic::getAt(size_t idx) const {
    if (idx >= n) throw "Index is out of range";
    return arr[idx];
}

dynamic::dynamic(const dynamic& other) {
    n = other.n;
    arr = new int[n];
    for (size_t i = 0; i < n; i++) arr[i] = other.arr[i];
}

void dynamic::pushBack(int val) {
    if (val < -100 || val > 100) throw "Value must be from -100 to 100";
    int* newest = new int[n + 1];
    for (size_t i = 0; i < n; i++) newest[i] = arr[i];
    newest[n] = val;
    delete[] arr;
    arr = newest;
    n++;
}

dynamic dynamic::addWith(const dynamic& other) const {
    dynamic r(*this);
    for (size_t i = 0; i < r.n; i++) {
        if (i < other.n) r.arr[i] += other.arr[i];
        if (r.arr[i] < -100 || r.arr[i] > 100) throw "Result out of range";
    }
    return r;
}

dynamic dynamic::subWith(const dynamic& other) const {
    dynamic r(*this);
    for (size_t i = 0; i < r.n; i++) {
        if (i < other.n) r.arr[i] -= other.arr[i];
        if (r.arr[i] < -100 || r.arr[i] > 100) throw "Result of subtraction is outside the range from -100 to 100";
    }
    return r;
}

std::string now() {
    time_t t = time(nullptr);
    tm* z = localtime(&t);
    char buf[64];
    strftime(buf, 64, "%Y-%m-%d_%H-%M-%S", z);
    return std::string(buf);
}

ArrTxt::ArrTxt(size_t len) : dynamic(len) {}
ArrTxt::ArrTxt(const dynamic& other) : dynamic(other) {}

void ArrTxt::save() const {
    std::string fname = now() + ".txt";
    std::ofstream f(fname);
    for (size_t i = 0; i < n; i++) f << arr[i] << "\n";
}

ArrCSV::ArrCSV(size_t len) : dynamic(len) {}
ArrCSV::ArrCSV(const dynamic& other) : dynamic(other) {}

void ArrCSV::save() const {
    std::string fname = now() + ".csv";
    std::ofstream f(fname);
    for (size_t i = 0; i < n; i++) {
        f << arr[i];
        if (i + 1 < n) f << ",";
    }
}