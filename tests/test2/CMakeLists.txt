# Create test executable
add_executable(test2
    main.c
)

# Link against the library
target_link_libraries(test2
    PRIVATE CJSON
)