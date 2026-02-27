cmake_minimum_required(VERSION 3.28)
project(task_2)

set(CMAKE_CXX_STANDARD 17)

# Корень проекта как базовый путь для #include
include_directories(${CMAKE_SOURCE_DIR})

add_executable(task_2
    main.cpp
    model/Dish.cpp
    model/Menu.cpp
    model/Order.cpp
    strategy/Strategy.cpp
    actors/Customer.cpp
    actors/Chef.cpp
    simulation/Cafe.cpp
)
