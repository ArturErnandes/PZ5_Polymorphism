#include "prog.h"
#include <iostream>

int main() {
    try {
        int len;
        std::cin >> len;

        dynamic a(len);
        for (int i = 0; i < len; i++) a.setAt(i, i);

        ArrTxt txt(a);
        ArrCSV csv(a);

        txt.save();
        csv.save();

        return 0;
    }
    catch (const char* m) {
        std::cout << m << std::endl;
    }
}