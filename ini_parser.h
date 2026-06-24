#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <algorithm>
#include <sstream>
#include <vector>
#include <stdexcept>

class ini_parser {
private:
    
    std::map<std::string, std::map<std::string, std::string>> data;

    s
    std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (std::string::npos == first) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }

    void parse(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть файл: " + filename);
        }

        std::string line;
        std::string current_section = "";
        int line_number = 0;

        while (std::getline(file, line)) {
            line_number++;
            line = trim(line);

            
            if (line.empty() || line[0] == ';') continue;

         
            size_t comment_pos = line.find(';');
            if (comment_pos != std::string::npos) {
                line = trim(line.substr(0, comment_pos));
            }

         
            if (line[0] == '[' && line.back() == ']') {
                current_section = trim(line.substr(1, line.length() - 2));
                if (current_section.empty()) {
                    throw std::runtime_error("Ошибка синтаксиса в строке " + std::to_string(line_number) + ": Имя секции пустое");
                }
            }
        
            else {
                size_t eq_pos = line.find('=');
                if (eq_pos == std::string::npos) {
                    throw std::runtime_error("Ошибка синтаксиса в строке " + std::to_string(line_number) + ": Ожидалось '='");
                }

                if (current_section.empty()) {
                    throw std::runtime_error("Ошибка синтаксиса в строке " + std::to_string(line_number) + ": Переменная вне секции");
                }

                std::string key = trim(line.substr(0, eq_pos));
                std::string value = trim(line.substr(eq_pos + 1));

                if (!key.empty()) {
                    data[current_section][key] = value;
                }
            }
        }
    }

public:
    ini_parser(const std::string& filename) {
        parse(filename);
    }

    template <typename T>
    T get_value(const std::string& query) {
        size_t dot_pos = query.find('.');
        if (dot_pos == std::string::npos) {
            throw std::invalid_argument("Неверный формат запроса. Используйте 'section.key'");
        }

        std::string section = query.substr(0, dot_pos);
        std::string key = query.substr(dot_pos + 1);

    
        if (data.find(section) == data.end()) {
            throw std::runtime_error("Секция '" + section + "' не найдена");
        }

        
        if (data[section].find(key) == data[section].end()) {
            
            std::string msg = "Ключ '" + key + "' не найден в секции '" + section + "'. ";
            msg += "Доступные ключи: ";
            for (auto const& [k, v] : data[section]) {
                msg += k + " ";
            }
            throw std::runtime_error(msg);
        }

        std::string val_str = data[section][key];
        if (val_str.empty()) {
            throw std::runtime_error("Значение для '" + query + "' пусто");
        }

       
        std::stringstream ss(val_str);
        T result;
        if (!(ss >> result)) {
            throw std::runtime_error("Ошибка преобразования типа для '" + query + "'");
        }
        return result;
    }
};


template <>
std::string ini_parser::get_value<std::string>(const std::string& query) {
    size_t dot_pos = query.find('.');
    std::string section = query.substr(0, dot_pos);
    std::string key = query.substr(dot_pos + 1);

    if (data.count(section) && data[section].count(key)) {
        return data[section][key];
    }
    throw std::runtime_error("Значение не найдено: " + query);
}
