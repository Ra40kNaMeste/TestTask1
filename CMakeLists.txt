cmake_minimum_required(VERSION 3.12)
project(XMLParser CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    add_subdirectory(windows)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    add_subdirectory(linux)
endif()
add_library(xml_parser
    src/xml_parser.cpp
    src/node_builder.cpp
    src/node_builder_context.cpp
    src/nodes.cpp
    src/generator.cpp
)
find_package(tinyxml2 REQUIRED)
target_link_libraries(xml_parser PRIVATE tinyxml2)



target_include_directories(xml_parser
  PUBLIC
        include
)
target_include_directories(xml_parser PRIVATE
  tinyxml2
)


if(NOT DEFINED BUILD_TESTING)
    option(BUILD_TESTING "Build the testing tree" ON)
endif()
if(BUILD_TESTING)
 include(FetchContent)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
  )

  # For Windows: Prevent overriding the parent project's compiler/linker settings
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)


  enable_testing()

  add_executable(
    tests
    tests/xml_parser_tests.cc
  )
  target_link_libraries(
    tests
    GTest::gtest_main
    GTest::gmock
    xml_parser
  )

  include(GoogleTest)
  gtest_discover_tests(tests)
configure_file(tests/src/xml_parser_simply.xml src/xml_parser_simply.xml COPYONLY)
configure_file(tests/src/generator_simply.xml src/generator_simply.xml COPYONLY)
configure_file(tests/src/generator_simply_reference.c src/generator_simply_reference.c COPYONLY)

endif()
