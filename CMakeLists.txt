cmake_minimum_required(VERSION 3.20)
project(Statelis VERSION 0.1.0 LANGUAGES C)

option(STATELIS_BUILD_TESTS "Build Statelis tests" OFF)
option(STATELIS_BUILD_EXAMPLES "Build Statelis examples" OFF)
option(STATELIS_STRICT_WARNINGS "Enable strict target-local compiler warnings" ON)

add_library(statelis STATIC
    src/accumulate_minmax_i32.c
    src/anomaly_count_u32.c
    src/anomaly_zscore_q.c
    src/approx_mean_error_q.c
    src/bernoulli_loglik_q.c
    src/binary_entropy_q.c
    src/circular_weighted_mean_q.c
    src/classify_argmax_margin_i32.c
    src/classify_nearest2_i32.c
    src/classify_nearest3_i32.c
    src/cluster_assign_nearest_i32.c
    src/cluster_update_center_i32.c
    src/cross_entropy_q.c
    src/distance_histogram_l1_u32.c
    src/fault_vote5_bool.c
    src/fraction_mediant_i32.c
    src/frugal_median_step_i32.c
    src/gini_impurity_q.c
    src/hist_cdf_normalize_q.c
    src/hist_contrast_stretch_u8.c
    src/histogram_merge_u32.c
    src/histogram_min_nonzero_u32.c
    src/histogram_mode_u32.c
    src/histogram_range_u32.c
    src/histogram_sparsity_q.c
    src/huber_clip_i32.c
    src/interval_mean_u32.c
    src/js_divergence_binary_q.c
    src/kl_divergence_binary_q.c
    src/knn_second_index_u32.c
    src/mad3_i32.c
    src/mad5_i32.c
    src/mod_average_u32.c
    src/mutual_information_binary_q.c
    src/odds_probability_q.c
    src/predict_median3_i32.c
    src/probability_bayes_binary_q.c
    src/probability_conditional_q.c
    src/probability_cross_entropy_binary_q.c
    src/probability_entropy_binary_q.c
    src/probability_intersection_q.c
    src/probability_mix_q.c
    src/probability_odds_q.c
    src/probability_union_q.c
    src/queue_age_mean_u32.c
    src/remove_mean_i32.c
    src/score_argmax_i32.c
    src/score_argmin_i32.c
    src/sensor_vote_weighted_i32.c
    src/surprisal_q.c
    src/vote_plurality_u32.c
    src/weighted_slot_u32.c
)
add_library(Statelis::Statelis ALIAS statelis)
set_target_properties(statelis PROPERTIES EXPORT_NAME Statelis C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
target_compile_features(statelis PUBLIC c_std_99)
target_include_directories(statelis PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
if(STATELIS_STRICT_WARNINGS)
    if(MSVC)
        target_compile_options(statelis PRIVATE /W4 /WX)
    else()
        target_compile_options(statelis PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
install(TARGETS statelis EXPORT StatelisTargets ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR} INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/statelis DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT StatelisTargets FILE StatelisTargets.cmake NAMESPACE Statelis:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Statelis)
configure_package_config_file(cmake/StatelisConfig.cmake.in ${CMAKE_CURRENT_BINARY_DIR}/StatelisConfig.cmake INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Statelis)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/StatelisConfigVersion.cmake VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/StatelisConfig.cmake ${CMAKE_CURRENT_BINARY_DIR}/StatelisConfigVersion.cmake DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Statelis)

if(STATELIS_BUILD_TESTS)
    enable_testing()
    file(GLOB STATELIS_ROOT_TESTS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c)
    list(FILTER STATELIS_ROOT_TESTS EXCLUDE REGEX "/direct_coverage_gaps\.c$")
    foreach(test_source IN LISTS STATELIS_ROOT_TESTS)
        get_filename_component(test_name ${test_source} NAME_WE)
        string(SHA1 test_hash "${test_name}")
        string(SUBSTRING "${test_hash}" 0 8 test_short_hash)
        set(test_target statelis_t_${test_short_hash})
        add_executable(${test_target} ${test_source})
        target_link_libraries(${test_target} PRIVATE Statelis::Statelis)
        if((test_name STREQUAL "surprisal_q_differential" OR test_name STREQUAL "binary_entropy_q_differential") AND NOT MSVC)
            target_link_libraries(${test_target} PRIVATE m)
        endif()
        if(MSVC)
            target_compile_options(${test_target} PRIVATE /W4 /WX "/FI${CMAKE_CURRENT_SOURCE_DIR}/tests/enable_assert.h")
            target_compile_definitions(${test_target} PRIVATE _CRT_SECURE_NO_WARNINGS)
        else()
            target_compile_options(${test_target} PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG -include ${CMAKE_CURRENT_SOURCE_DIR}/tests/enable_assert.h)
        endif()
        add_test(NAME Statelis.Root.${test_name} COMMAND ${test_target})
    endforeach()

    add_executable(statelis_test_direct_coverage tests/direct_coverage_gaps.c)
    target_link_libraries(statelis_test_direct_coverage PRIVATE Statelis::Statelis)
    if(MSVC)
        target_compile_options(statelis_test_direct_coverage PRIVATE /W4 /WX "/FI${CMAKE_CURRENT_SOURCE_DIR}/tests/enable_assert.h")
    else()
        target_compile_options(statelis_test_direct_coverage PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG -include ${CMAKE_CURRENT_SOURCE_DIR}/tests/enable_assert.h)
    endif()
    add_test(NAME Statelis.DirectCoverage COMMAND statelis_test_direct_coverage)

    file(GLOB_RECURSE STATELIS_ARCHIVED_MODULE_TESTS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/tests/*.c)
    foreach(test_source IN LISTS STATELIS_ARCHIVED_MODULE_TESTS)
        get_filename_component(test_dir ${test_source} DIRECTORY)
        get_filename_component(module_dir ${test_dir} DIRECTORY)
        file(GLOB module_sources ${module_dir}/src/*.c)
        if(NOT module_sources)
            continue()
        endif()
        get_filename_component(test_name ${test_source} NAME_WE)
        string(SHA1 test_hash "${test_source}")
        string(SUBSTRING "${test_hash}" 0 10 test_short_hash)
        set(test_target statelis_m_${test_short_hash})
        add_executable(${test_target} ${test_source})
        target_link_libraries(${test_target} PRIVATE Statelis::Statelis)
        target_include_directories(${test_target} PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_include_migration
            ${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules
            ${module_dir} ${module_dir}/include ${module_dir}/src)
        if(MSVC)
            target_compile_options(${test_target} PRIVATE /W4 /WX "/FI${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h")
            target_compile_definitions(${test_target} PRIVATE _CRT_SECURE_NO_WARNINGS)
        else()
            target_compile_options(${test_target} PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG -include ${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h)
        endif()
        add_test(NAME Statelis.Module.${test_short_hash} COMMAND ${test_target})
    endforeach()

    file(GLOB STATELIS_PUBLIC_HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/statelis/*.h)
    foreach(header IN LISTS STATELIS_PUBLIC_HEADERS)
        get_filename_component(header_name ${header} NAME)
        string(REPLACE ".h" "" check_name ${header_name})
        set(check_source ${CMAKE_CURRENT_BINARY_DIR}/${check_name}_header_check.c)
        file(WRITE ${check_source} "#include <statelis/${header_name}>\nint main(void) { return 0; }\n")
        add_executable(statelis_header_${check_name} ${check_source})
        target_link_libraries(statelis_header_${check_name} PRIVATE Statelis::Statelis)
        add_test(NAME Statelis.Header.${check_name} COMMAND statelis_header_${check_name})
    endforeach()
    enable_language(CXX)
    set(cxx_check ${CMAKE_CURRENT_BINARY_DIR}/statelis_cpp_header_check.cpp)
    file(WRITE ${cxx_check} "#include <statelis/statelis.h>\nint main() { return 0; }\n")
    add_executable(statelis_cpp_header_check ${cxx_check})
    target_link_libraries(statelis_cpp_header_check PRIVATE Statelis::Statelis)
    add_test(NAME Statelis.Header.CXX COMMAND statelis_cpp_header_check)
endif()

if(STATELIS_BUILD_EXAMPLES)
    add_executable(statelis_approx_mean_error examples/approx_mean_error.c)
    target_link_libraries(statelis_approx_mean_error PRIVATE Statelis::Statelis)
endif()
