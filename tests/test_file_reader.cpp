#include <gtest/gtest.h>
#include "file_reader.h"
#include <fstream>

TEST(FileReaderTest, ReturnsFalseForMissingFile) {
    FileReader reader;
    EXPECT_FALSE(reader.readFile("non_existing_file.txt"));
}

TEST(FileReaderTest, ReadsExistingFileSuccessfully) {
    // Arrange
    std::ofstream testFile("test_data.txt");
    testFile << "Hello\nWorld";
    testFile.close();

    FileReader reader;

    // Act & Assert
    EXPECT_TRUE(reader.readFile("test_data.txt"));

    // Cleanup
     std::remove("test_data.txt");
}
