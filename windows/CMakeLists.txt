# Windows-specific settings
if(MSVC)
    add_compile_options(/W4 /WX)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
    # MinGW
    add_compile_options(-Wall -Wextra -pedantic)
endif()
