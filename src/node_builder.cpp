#include "node_builder.h"
#include "nodes.h"
#include <memory>
#include <vector>
void InportBuilder::interpret(NodeBuilderContext *context, const Block &block) {
  std::vector<Port> ports;
  std::shared_ptr<NodeInport> res =
      std::make_shared<NodeInport>(block.Name, block.portParameters);
  context->push_node(res);
}

void SumBuilder::interpret(NodeBuilderContext *context, const Block &block) {
  auto names = context->interpret_previous(block.SID);
  std::string inputs;
  if (block.parameters.find("Inputs") == block.parameters.end()) {
    inputs = std::string(names.size(), '+');
  } else {
    inputs = block.parameters.at("Inputs");
  }
  std::shared_ptr<NodeSum> res =
      std::make_shared<NodeSum>(block.Name, names, inputs);
  context->push_node(res);
}

void GainBuilder::interpret(NodeBuilderContext *context, const Block &block) {
  auto names = context->interpret_previous(block.SID);
  if (names.size() != 1)
    return;
  std::shared_ptr<NodeGain> res = std::make_shared<NodeGain>(
      block.Name, names[0], std::stod(block.parameters.at("Gain")));
  context->push_node(res);
}

void UnitDelayBuilder::interpret(NodeBuilderContext *context,
                                 const Block &block) {
  auto names = context->get_previous(block.SID);
  if (names.size() != 1)
    return;
  auto nodes = context->get_nodes();
  std::shared_ptr<NodeUnitDelay> res =
      std::make_shared<NodeUnitDelay>(block.Name, names[0]);
  context->lazy_push_back(res);
}

void OutportBuilder::interpret(NodeBuilderContext *context,
                               const Block &block) {
  auto names = context->interpret_previous(block.SID);
  if (names.size() != 1)
    return;
  std::shared_ptr<NodeOutport> res =
      std::make_shared<NodeOutport>(block.Name, names[0]);
  context->push_node(res);
}
