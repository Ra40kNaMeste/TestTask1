#include <nodes.h>

NodeInport::NodeInport(const std::string &name, const std::vector<Port> &ports)
    : NodeBase(name) {
  _ports = ports;
}
void NodeInport::NodeInport::write_ext_ports(
    std::shared_ptr<std::ostream> stream) {
  for (auto port : _ports) {
    *stream << "\t{\"" << port.Name << "\", &nwocg." << get_simply_name()
            << ", " << port.number << "},\r\n";
  }
}

void NodeInport::write_struct(std::shared_ptr<std::ostream> stream) {
  *stream << "\tdouble " << get_simply_name() << ";\r\n";
}

NodeSum::NodeSum(const std::string &name,
                 const std::vector<std::string> &values,
                 const std::string &inputs)
    : NodeBase(name) {
  _values = values;
  _inputs = inputs;
}
void NodeSum::write_generated_step(std::shared_ptr<std::ostream> stream) {
  *stream << "\tnwocg." << get_simply_name() << " = ";
  int size = _values.size();
  if (size != 0) {
    *stream << "\tnwocg." << convert_to_simply_name(_values[0]);
  }

  for (int i = 1; i < size; ++i) {
    if (i < _inputs.size())
      *stream << " " << _inputs.at(i);
    *stream << " nwocg." << convert_to_simply_name(_values[i]);
  }
  *stream << ";\r\n";
}

void NodeSum::write_struct(std::shared_ptr<std::ostream> stream) {
  *stream << "\tdouble " << get_simply_name() << ";\r\n";
}
NodeGain::NodeGain(const std::string &name, const std::string &value,
                   double gain)
    : NodeBase(name) {
  _value = value;
  _gain = gain;
}

void NodeGain::write_generated_step(std::shared_ptr<std::ostream> stream) {
  *stream << "\tnwocg." << get_simply_name() << " = nwocg."
          << convert_to_simply_name(_value) << " * " << _gain << ";\r\n";
}
void NodeGain::write_struct(std::shared_ptr<std::ostream> stream) {
  *stream << "\tdouble " << get_simply_name() << ";\r\n";
}

NodeUnitDelay::NodeUnitDelay(const std::string &name,
                             const std::string mem_name)
    : NodeBase(name) {
  _mem_name = mem_name;
}
void NodeUnitDelay::write_init(std::shared_ptr<std::ostream> stream) {
  *stream << "\tnwocg." << get_simply_name() << " = 0;\r\n";
}
void NodeUnitDelay::write_generated_step(std::shared_ptr<std::ostream> stream) {
  *stream << "\tnwocg." << get_simply_name() << " = nwocg." << _mem_name
          << ";\r\n";
}
void NodeUnitDelay::write_struct(std::shared_ptr<std::ostream> stream) {
  *stream << "\tdouble " << get_simply_name() << ";\r\n";
}

NodeOutport::NodeOutport(const std::string &name,
                         const std::string &pre_node_name)
    : NodeBase(name) {
  _pre_node_name = pre_node_name;
}
void NodeOutport::write_ext_ports(std::shared_ptr<std::ostream> stream) {
  *stream << "\t{\"" << get_simply_name() << "\", &nwocg." << _pre_node_name
          << ", 0},\r\n";
}
