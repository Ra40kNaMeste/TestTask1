#pragma once

#include <algorithm>
#include <memory>
#include <ostream>
#include <string>
#include <vector>
#include <xml_parser.h>
class NodeBase {
public:
  NodeBase(const std::string &name) { _name = name; }
  virtual ~NodeBase() {}
  std::string get_name() { return _name; }
  std::string get_simply_name() { return convert_to_simply_name(_name); }
  virtual void write_struct(std::shared_ptr<std::ostream> stream) {}
  virtual void write_init(std::shared_ptr<std::ostream> stream) {}
  virtual void write_generated_step(std::shared_ptr<std::ostream> stream) {}
  virtual void write_ext_ports(std::shared_ptr<std::ostream> stream) {}
  std::string convert_to_simply_name(std::string name) {
    name.erase(std::remove_if(name.begin(), name.end(),
                              [](unsigned char c) { return std::isspace(c); }),
               name.end());
    return name;
  };

private:
  std::string _name;
};
class NodeInport : public NodeBase {
public:
  NodeInport(const std::string &name, const std::vector<Port> &ports);
  virtual void write_struct(std::shared_ptr<std::ostream> stream) override;
  virtual ~NodeInport() {}
  virtual void write_ext_ports(std::shared_ptr<std::ostream> stream) override;

private:
  std::vector<Port> _ports;
};
class NodeSum : public NodeBase {
public:
  NodeSum(const std::string &name, const std::vector<std::string> &values,
          const std::string &inputs);
  virtual void write_struct(std::shared_ptr<std::ostream> stream) override;
  virtual ~NodeSum() {}
  virtual void
  write_generated_step(std::shared_ptr<std::ostream> stream) override;

private:
  std::vector<std::string> _values;
  std::string _inputs;
};

class NodeGain : public NodeBase {
public:
  NodeGain(const std::string &name, const std::string &value, double gain);
  virtual ~NodeGain() {}
  virtual void write_struct(std::shared_ptr<std::ostream> stream) override;

  virtual void
  write_generated_step(std::shared_ptr<std::ostream> stream) override;

private:
  std::string _value;
  double _gain;
};

class NodeUnitDelay : public NodeBase {
public:
  NodeUnitDelay(const std::string &name, const std::string mem_name);
  virtual ~NodeUnitDelay() {}
  virtual void write_struct(std::shared_ptr<std::ostream> stream) override;

  virtual void write_init(std::shared_ptr<std::ostream> stream) override;
  virtual void
  write_generated_step(std::shared_ptr<std::ostream> stream) override;

private:
  std::string _mem_name;
};
class NodeOutport : public NodeBase {
public:
  NodeOutport(const std::string &name, const std::string &pre_node_name);
  virtual ~NodeOutport() {}
  virtual void write_ext_ports(std::shared_ptr<std::ostream> stream) override;

private:
  std::string _pre_node_name;
};
