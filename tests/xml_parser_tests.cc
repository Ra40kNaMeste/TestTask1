#include "generator.h"
#include <algorithm>
#include <fstream>
#include <gtest/gtest.h>
#include <memory>
#include <ostream>
#include <xml_parser.h>

std::string readFile(const std::string &filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open file: " + filename);
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  return buffer.str();
}

// Функция для проверки существования файла
bool fileExists(const std::string &filename) {
  std::ifstream file(filename);
  return file.good();
}
TEST(XmlParserTests, simply_blocks) {

  std::string document = readFile("src/xml_parser_simply.xml");
  XMLParser parser;
  auto res = parser.parse(document);
  ASSERT_EQ(res.blocks.size(), 2);
  auto block1 = res.blocks[0];
  ASSERT_STREQ(block1.Name.c_str(), "feedback");
  ASSERT_EQ(block1.BlockType, BlockTypes::Inport);
  ASSERT_EQ(block1.SID, 18);
  ASSERT_EQ(block1.portParameters.size(), 1);
  ASSERT_EQ(block1.portParameters[0].number, 1);
  ASSERT_EQ(block1.parameters.size(), 1);
  ASSERT_EQ(block1.parameters["Port"], "2");
}
TEST(XmlParserTests, simply_lines) {

  std::string document = readFile("src/xml_parser_simply.xml");
  XMLParser parser;
  auto res = parser.parse(document);
  ASSERT_EQ(res.lines.size(), 2);
  auto line1 = res.lines[1];
  ASSERT_EQ(res.lines[0].branches.size(), 1);
  ASSERT_EQ(res.lines[0].branches[0].TargetId, 17);
  ASSERT_EQ(res.lines[0].branches[0].Port, 2);
  ASSERT_EQ(line1.Src.Port, 1);
  ASSERT_EQ(line1.Src.TargetId, 17);
  ASSERT_EQ(line1.branches.size(), 2);

  ASSERT_EQ(line1.branches[0].TargetId, 25);
}

std::string removeAllWhitespaceAlgorithm(const std::string &input) {
  std::string result = input;
  result.erase(std::remove_if(result.begin(), result.end(),
                              [](unsigned char c) { return std::isspace(c); }),
               result.end());
  return result;
}

TEST(GeeneratorTests, simply) {
  // Считываем xml-документ
  std::string document = readFile("src/generator_simply.xml");
  Generator generator;
  auto stream = std::make_shared<std::ostringstream>();
  // Генерируем код
  generator.generate(document, stream);

  std::string reference = readFile("src/generator_simply_reference.c");
  // Проверяем его на соответсвие референсу
  ASSERT_STREQ(removeAllWhitespaceAlgorithm(stream->str()).c_str(),
               removeAllWhitespaceAlgorithm(reference).c_str());
}
