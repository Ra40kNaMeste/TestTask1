#pragma once

#include <i_node_builder.h>
#include <memory>
#include <nodes.h>
#include <vector>
#include <xml_parser.h>
class NodeBuilderContext {
public:
  NodeBuilderContext(
      std::shared_ptr<System> system,
      const std::map<BlockTypes, std::shared_ptr<INodeBuilder>> &builders);

  // Интерпретирует все предыдущие ноды нода с id и возвращает список имён
  // дочерних элементов. Грубо говоря get_pervious + interpret_block
  std::vector<std::string> interpret_previous(int id);
  // Возвращает только имена предыдущих нодов. Нужен для избежания зацикливания
  std::vector<std::string> get_previous(int id);

  // Добавляет нод в конец. Вызывать в builder'ах
  void push_node(std::shared_ptr<NodeBase> node);
  // Добавляет нод по окончанию интерпретиации (в функции fet_nodes)
  void lazy_push_back(std::shared_ptr<NodeBase> node);
  // Выдаёт все интерпретируемые ноды
  std::vector<std::shared_ptr<NodeBase>> get_nodes();
  // Интерпретирует блок
  void interpret_block(const Block &block);

private:
  std::vector<Block> get_previous_blocks(int id);

  std::shared_ptr<System> _system;

  std::vector<std::string> _names;
  std::vector<std::shared_ptr<NodeBase>> _nodes;

  std::vector<std::shared_ptr<NodeBase>> _lazy_nodes;

  std::map<BlockTypes, std::shared_ptr<INodeBuilder>> _builders;
};
