#include "ini_parser.h"
#include <iostream>

int main() {
    
    setlocale(LC_ALL, "Russian");

    try {
        
        std::ofstream file("test.ini");
        file << "[Section1]\n"
            << "var1=5.2 ; Число с точкой\n"
            << "var2=Привет_Мир\n\n"
            << "[Section2]\n"
            << "Mode=1\n"
            << "Vid=\n\n"
            << "[Section1]\n"
            << "var3=Значение_3\n"
            << "var1=10 ; Переприсваивание";
        file.close();

        
        ini_parser parser("test.ini");

     
        auto v1 = parser.get_value<double>("Section1.var1");
        std::cout << "Section1.var1 = " << v1 << " (тип double)" << std::endl;

        auto v2 = parser.get_value<std::string>("Section1.var2");
        std::cout << "Section1.var2 = " << v2 << " (тип string)" << std::endl;

        auto v3 = parser.get_value<int>("Section2.Mode");
        std::cout << "Section2.Mode = " << v3 << " (тип int)" << std::endl;

      
        std::cout << "\nПроверка подсказки при ошибке в ключе:" << std::endl;
        std::cout << parser.get_value<std::string>("Section1.varX") << std::endl;

    }
    catch (const std::exception& ex) {
        std::cerr << "[ОШИБКА]: " << ex.what() << std::endl;
    }

    return 0;
}