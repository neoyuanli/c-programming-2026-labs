# --- Create an executable for EACH .c file ---
# Each executable will have the same name as the .c file (without the extension)
add_executable(address address.c)
add_executable(hello hello.c)
add_executable(hex hex.c)

# --- Register each executable as a test in CTest ---
# When you run 'ctest', it will execute each of these programs.
# If a program exits with code 0 (meaning no asserts failed), the test passes.
add_test(NAME Test_address COMMAND address)
add_test(NAME Test_hello COMMAND hello)
add_test(NAME Test_hex COMMAND hex)
