# Create test executable
add_executable(test1
    main.c
)

# Link against the library
target_link_libraries(test1
    PRIVATE CJSON
)