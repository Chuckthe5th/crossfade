add_executable(ProgressMapperTest
  ProgressMapperTest.cpp
  ${REPO_ROOT}/lib/KOReaderSync/ProgressMapper.cpp
  ${REPO_ROOT}/lib/Epub/Epub/htmlEntities.cpp
  ${REPO_ROOT}/lib/Utf8/Utf8.cpp
)
target_include_directories(ProgressMapperTest PRIVATE
  stubs
  ${REPO_ROOT}/lib/KOReaderSync
  ${REPO_ROOT}/lib/Epub
  ${REPO_ROOT}/lib/Utf8
)
target_link_libraries(ProgressMapperTest PRIVATE crosspoint_test_common GTest::gtest_main)
# CMake 3.16 supports extracting ZIP entries through the tar command.
execute_process(
  COMMAND ${CMAKE_COMMAND} -E tar xf "${CMAKE_CURRENT_SOURCE_DIR}/../epubs/test_br_section_break.epub" OEBPS/chapter2.xhtml
  WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
  RESULT_VARIABLE extract_result
)
if(NOT extract_result EQUAL 0)
  message(FATAL_ERROR "Could not extract progress mapper test chapter")
endif()
gtest_discover_tests(ProgressMapperTest)
