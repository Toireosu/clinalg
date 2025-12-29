add_executable(test_vector test_vector.c)
target_link_libraries(test_vector PRIVATE linalg)
add_test(NAME test_vector COMMAND test_vector)

add_executable(test_matrix test_matrix.c)
target_link_libraries(test_matrix PRIVATE linalg)
add_test(NAME test_matrix COMMAND test_matrix)

add_executable(test_quaternion test_quaternion.c)
target_link_libraries(test_quaternion PRIVATE linalg)
add_test(NAME test_quaternion COMMAND test_quaternion)

add_executable(test_trig test_trig.c)
target_link_libraries(test_trig PRIVATE linalg)
add_test(NAME test_trig COMMAND test_trig)