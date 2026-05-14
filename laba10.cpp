
#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <stdexcept>
#include <windows.h>  


void setConsoleUTF8() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// Конвейер 
template<class T>
class MyPipeline {
private:
    // Структура для хранения одного шага 
    struct Step {
        std::string name;                
        std::function<T(T)> func;        
    };

    std::vector<Step> steps;  // все шаги к

public:
    
    MyPipeline() = default;

    
    size_t size() const {
        return steps.size();
    }

    bool empty() const {
        return steps.empty();
    }

    void clear() {
        steps.clear();
    }

    //  Добавление шага 
    template<class F>
    void addStep(const std::string& name, F func) {
        if (name.empty()) {
            throw std::invalid_argument("Имя шага не может быть пустым");
        }
        steps.push_back({ name, func });
    }

    // Удаление шага 
    void removeStep(size_t index) {
        if (index >= steps.size()) {
            throw std::out_of_range("Индекс вне диапазона");
        }
        steps.erase(steps.begin() + index);
    }

    // Полный запуск конвейера всех шагов  
    T run(T value) const {
        T current = value;
        for (const auto& step : steps) {
            current = step.func(current);
        }
        return current;
    }

    // Трассировка 
    std::vector<T> trace(T value) const {
        std::vector<T> results;
        T current = value;
        for (const auto& step : steps) {
            current = step.func(current);
            results.push_back(current);
        }
        return results;
    }

   
    template<class U>
    friend std::ostream& operator<<(std::ostream& os, const MyPipeline<U>& pipeline);
};


// Перегрузка оператора вывода

template<class T>
std::ostream& operator<<(std::ostream& os, const MyPipeline<T>& pipeline) {
    os << "Конвейер содержит " << pipeline.size() << " шагов:\n";
    for (size_t i = 0; i < pipeline.steps.size(); ++i) {
        os << "  " << i << ") " << pipeline.steps[i].name << "\n";
    }
    return os;
}


//  Функция для демонстрации работы с int

void IntPipeline() {
    std::cout << "\nMyPipeline<int> \n";

   
    MyPipeline<int> pipeline;

    // Добавляем 3 шага
    pipeline.addStep("умножить на 2", [](int x) { return x * 2; });
    pipeline.addStep("прибавить 5", [](int x) { return x + 5; });
    pipeline.addStep("возвести в квадрат", [](int x) { return x * x; });

    // Выводим информацию о конвейере
    std::cout << pipeline;

    // Демонстрация run
    int input = 3;
    int result = pipeline.run(input);
    std::cout << "\nrun(" << input << ") = " << result << std::endl;

    // Демонстрация trace
    std::vector<int> traceResult = pipeline.trace(input);
    std::cout << "trace(" << input << ") = [ ";
    for (int val : traceResult) {
        std::cout << val << " ";
    }
    std::cout << "]" << std::endl;
}


//  демонстрация работы с string

void StringPipeline() {
    std::cout << "\nMyPipeline<std::string> \n";

    // Создаём конвейер для строк
    MyPipeline<std::string> pipeline;

    // Добавляем 3 шага
    pipeline.addStep("добавить приветствие", [](std::string s) {
        return "Привет, " + s;
        });

    pipeline.addStep("добавить восклицание", [](std::string s) {
        return s + "!!!";
        });
    pipeline.addStep("добавить восклицание", [](std::string s) {
        return s + "***";
        });
    

    // Выводим информацию о конвейере
    std::cout << pipeline;

    // Демонстрация run()
    std::string input = "мир";
    std::string result = pipeline.run(input);
    std::cout << "\nrun(\"" << input << "\") = \"" << result << "\"" << std::endl;
}


//  исключения

void Exception() {
    std::cout << "\nДЕМОНСТРАЦИЯ ИСКЛЮЧЕНИЯ \n";

    MyPipeline<int> pipeline;
    pipeline.addStep("тестовый шаг", [](int x) { return x; });

    std::cout << "Пытаемся удалить шаг с индексом 100...\n";

    try {
        // Это вызовет исключение, так как индекса 100 нет
        pipeline.removeStep(100);
    }
    catch (const std::out_of_range& e) {
        std::cout << "Перехвачено исключение: " << e.what() << std::endl;
    }

    std::cout << "\n(пустое имя шага):\n";

    try {
      
        pipeline.addStep("", [](int x) { return x; });
    }
    catch (const std::invalid_argument& e) {
        std::cout << " Перехвачено исключение: " << e.what() << std::endl;
    }
}


int main() {

    setConsoleUTF8();

    IntPipeline();
    StringPipeline();
    Exception();

    return 0;
}