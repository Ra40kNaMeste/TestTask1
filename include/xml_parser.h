#pragma once

#include <map>
#include <string>
#include <vector>

enum BlockTypes { Inport, Sum, Gain, UnitDelay, Outport, Unknow };

BlockTypes str2block_type(const std::string &value);

struct Port {
  std::string Name;
  int number;
};

struct Block {
  BlockTypes BlockType;
  std::string Name;
  int SID;
  std::map<std::string, std::string> parameters;
  std::vector<Port> portParameters;
};

struct Dst {
  int TargetId;
  int Port;
};
Dst str2Dst(const std::string &dstString);

struct Line {
  Dst Src;
  std::vector<Dst> branches;
};

struct System {
  std::vector<Block> blocks;
  std::vector<Line> lines;
};

class XMLParser {
public:
  System parse(const std::string &xmlContent);

private:
  bool shouldSkipParameter(const std::string &paramName);
};
