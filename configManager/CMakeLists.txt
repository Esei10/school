cmake_minimum_required(VERSION 4.1)
project(configManager)

set(CMAKE_CXX_STANDARD 20)
add_executable(new_target main.cpp
        Types.h
        Helpers.cpp
        Helpers.h
        GenericHashMap.h
        GenricHashMap.cpp
        EntryGroupType.cpp
        EntryGroupType.h)
