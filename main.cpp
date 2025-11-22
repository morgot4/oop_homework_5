#include "custom_memory_resource.h"
#include "pmr_vector.h"
#include <iostream>
#include <string>

struct Person {
    std::string name;
    int age;
    
    Person() : name(""), age(0) {}
    Person(std::string n, int a) : name(n), age(a) {}
};

int main() {

    
    lab::CustomMemoryResource memory_resource;
    std::pmr::polymorphic_allocator<int> int_alloc(&memory_resource);
    
    lab::Vector<int> vec(int_alloc);
    
    for (int i = 1; i <= 10; ++i) {
        vec.push_back(i * 10);
    }
    
    std::cout << "Размер: " << vec.size() << std::endl;
    std::cout << "Элементы: ";
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i] << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Итератор: ";
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    
    vec[0] = 999;
    std::cout << "После vec[0]=999: " << vec[0] << std::endl;
    
    vec.pop_back();
    std::cout << "После pop_back размер: " << vec.size() << std::endl;

    std::pmr::polymorphic_allocator<Person> person_alloc(&memory_resource);
    lab::Vector<Person> people(person_alloc);
    
    people.push_back(Person("Иван", 25));
    people.push_back(Person("Мария", 30));
    people.push_back(Person("Петр", 35));
    
    std::cout << "Сотрудники:" << std::endl;
    for (size_t i = 0; i < people.size(); ++i) {
        std::cout << people[i].name << ", " << people[i].age << " лет" << std::endl;
    }
    
    std::cout << std::endl << "Статистика памяти:" << std::endl;
    std::cout << "Выделено: " << memory_resource.get_total_allocated() << " байт" << std::endl;
    std::cout << "Освобождено: " << memory_resource.get_total_deallocated() << " байт" << std::endl;
    return 0;
}
