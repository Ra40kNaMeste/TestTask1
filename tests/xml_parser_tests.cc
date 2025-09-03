#include <fstream>
#include <gtest/gtest.h>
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
  ASSERT_EQ(block1.portParameters.size(), 2);
  ASSERT_NE(block1.portParameters.find("PortNumber"),
            block1.portParameters.end());
  ASSERT_EQ(block1.portParameters["PortNumber"], "1");
  ASSERT_EQ(block1.parameters.size(), 1);
  ASSERT_NE(block1.parameters.find("Port"), block1.portParameters.end());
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
