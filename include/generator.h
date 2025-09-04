#pragma once

#include <memory>
#include <ostream>
class Generator {
public:
  Generator() {}
  ~Generator() {}
  void generate(const std::string &xml_document,
                std::shared_ptr<std::ostream> output);
};
