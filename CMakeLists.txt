cmake_minimum_required(VERSION 3.16)

project(CommandHandler LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(CommandHandler STATIC
  # CommandHandler_global.h
  commandhandler.cpp
  commandhandler.h
  json.h json.cpp

)


# --- CRITICAL PART FOR INCLUDING HEADERS ---
# Use generator expressions to specify include paths for build time and install time.
target_include_directories(CommandHandler PUBLIC
    # $<BUILD_INTERFACE:...> is for when CommandHandler is being built
    # and used within the same CMake build tree (e.g., via add_subdirectory).
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>

    # $<INSTALL_INTERFACE:...> is for when CommandHandler is installed and
    # then found by another project using find_package.
    # We'll assume headers are installed in a sub-directory named "CommandHandler"
    # under the system's include directory.
    $<INSTALL_INTERFACE:include/CommandHandler>
)

target_link_libraries(CommandHandler PRIVATE
  Qt6::Core
)
target_link_libraries(CommandHandler PRIVATE Qt6::Core)
target_link_libraries(CommandHandler PRIVATE Qt6::Core)

target_compile_definitions(CommandHandler PRIVATE
  COMMANDHANDLER_LIBRARY)





# --- Installation Rules ---

# Define installation directories relative to CMAKE_INSTALL_PREFIX
set(INSTALL_INCLUDE_DIR "include/CommandHandler")
set(INSTALL_LIB_DIR "lib")
set(INSTALL_CMAKE_DIR "lib/cmake/CommandHandler") # Directory for CMake config files

# Install the library files
install(TARGETS CommandHandler
    EXPORT CommandHandlerTargets # This name is used for the export set
    ARCHIVE DESTINATION ${INSTALL_LIB_DIR}
    LIBRARY DESTINATION ${INSTALL_LIB_DIR}
    RUNTIME DESTINATION bin # For Windows DLLs etc.
)

# Install the header files
# Corrected syntax for install(DIRECTORY)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/
    DESTINATION ${INSTALL_INCLUDE_DIR}
    FILES_MATCHING PATTERN "*.h" # Only copy header files
)

# --- Create and Install CMake package configuration files ---

# We need to create a CMake config file that find_package can use.
# This involves creating a template file and then installing it.

# Ensure the CMakePackageConfigHelpers module is included if available and needed
# If write_package_config_file is not found, we can create the config manually or simplify.
# For now, let's try to use the install(EXPORT) which is more standard.

# Generate the config file for find_package
# This creates CommandHandlerConfig.cmake which find_package will use.
install(EXPORT CommandHandlerTargets
    FILE CommandHandlerConfig.cmake
    NAMESPACE CommandHandler:: # Namespace for targets, e.g., CommandHandler::CommandHandler
    DESTINATION ${INSTALL_CMAKE_DIR}
)

# Create a configuration file template that describes the package.
# This template will be used to generate the final CommandHandlerConfig.cmake
# when CommandHandler is installed.
# It's a bit involved, but necessary for robust find_package support.
# Let's simplify this part for now and focus on the core install() commands.
# If find_package becomes an issue later, we can add more complex config file generation.

# A simpler approach for config file generation might be needed if the above fails.
# The key is that CommandHandlerConfig.cmake tells CMake about the installed library.

# Minimal install for config files (if the above complex setup fails)
# This basic install will put a file named CommandHandlerConfig.cmake in the specified directory.
# You might need to manually create the content of this file if the automatic generation fails.
# For now, let's rely on the install(EXPORT) to generate the basic config file.
