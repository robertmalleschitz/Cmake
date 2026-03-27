################################################################################
##
## @brief    Steps to run the unit test with the Google test framework
##
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
##
################################################################################

Step 1: Clone the GTest repository from https://github.com/google/googletest.git
	into the path: "C:\Users\YourUserName\.gtest"
	
Step 2  Open a Shell or CMD an navigate to "C:\Users\YourUserName\.gtest"!
	$ cd C:\Users\YourUserName\.gtest >
	$ git clone https://github.com/google/googletest.git C:\Users\<YourUserName>\.gtest

Step 3: Create a build Folder!
	$ mkdir build
	$ cd build

Step 4: Configure CMake!
	$ cmake ..

Step 5: Make the build!
	$ cmake --build build

################################################################################
## Build GTest for Debug-Mode: 
################################################################################
Step 1: Clone the GTest repository from https://github.com/google/googletest.git
	into the path: "C:\Users\YourUserName\.gtest"
	$ git clone https://github.com/google/googletest.git C:\Users\<YourUserName>\.gtest

Step 2: Open a Shell or CMD an navigate to your /.gTest Folder!
	$ cd C:\Users\<YourUserName>\.gtest >

Step 3: Configure CMake while creating Folder build/Debug!
	$ cmake - G "<YourCompiler>" -S . -B build/Debug -DCMAKE_BUILD_TYPE=Debug

Step 4: Make the build!
	$ cmake --build build/Debug --config Debug

################################################################################
## Build GTest for Release-Mode: 
################################################################################
Step 1: Clone the GTest repository from https://github.com/google/googletest.git
	into the path: "C:\Users\YourUserName\.gtest"
	$ git clone https://github.com/google/googletest.git C:\Users\<YourUserName>\.gtest

Step 2: Open a Shell or CMD an navigate to your /.gTest Folder!
	$ cd C:\Users\<YourUserName>\.gtest >

Step 3: Configure CMake while creating Folder build/Release!
	$ cmake - G "<YourCompiler>" -S . -B build/Release -DCMAKE_BUILD_TYPE=Release

Step 4: Make the build!
	$ cmake --build build/Release --config Release --clean-first