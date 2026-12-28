if("unit" IN_LIST ENABLE_TESTS OR "functional" IN_LIST ENABLE_TESTS)
  set(THREADS_PREFER_PTHREAD_FLAG ON)
  find_package(Threads REQUIRED)

  include(FetchContent)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/releases/download/v1.18.0/googletest-1.18.0.tar.gz
    URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
    PATCH_COMMAND git --git-dir=. apply --ignore-whitespace ${CMAKE_CURRENT_SOURCE_DIR}/gtest-cmake-4_5-fix.patch
  )
  FetchContent_MakeAvailable(googletest)

  include(GoogleTest)
endif()

if("unit" IN_LIST ENABLE_TESTS)
  add_subdirectory(UnitTests)
endif()

if("functional" IN_LIST ENABLE_TESTS)
  add_subdirectory(FunctionalTests)
endif()
