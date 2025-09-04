#include "generator.h"
#include "node_builder.h"
#include "node_builder_context.h"
#include "xml_parser.h"
#include <algorithm>
#include <iterator>
#include <memory>
void Generator::generate(const std::string &xml_document,
                         std::shared_ptr<std::ostream> output) {
  //Парсим текст
  XMLParser parser;
  auto system = parser.parse(xml_document);
  //Создаём контекст
  std::map<BlockTypes, std::shared_ptr<INodeBuilder>> builders = {
      {BlockTypes::Outport, std::make_shared<OutportBuilder>()},
      {BlockTypes::Gain, std::make_shared<GainBuilder>()},
      {BlockTypes::Sum, std::make_shared<SumBuilder>()},
      {BlockTypes::Inport, std::make_shared<InportBuilder>()},
      {BlockTypes::UnitDelay, std::make_shared<UnitDelayBuilder>()}};
  std::shared_ptr<System> systemPtr =
      std::make_shared<System>(std::move(system));

  NodeBuilderContext context(systemPtr, builders);
  //Находим все блоки выходов. От них будем интерпретировать
  std::vector<Block> outputs;
  std::copy_if(systemPtr->blocks.begin(), systemPtr->blocks.end(),
               std::back_inserter(outputs), [&](const Block &block) {
                 return block.BlockType == BlockTypes::Outport;
               });

  //Интерпретируем все выходы
  for (auto output : outputs) {
    context.interpret_block(output);
  }
  //Записываем код c в поток
  auto nodes = context.get_nodes();
  *output << R"DELIMITER(#include "nwocg_run.h"
#include <math.h>
static struct
{
)DELIMITER";

  for (auto node : nodes) {
    node->write_struct(output);
  }
  *output << R"DELIMITER( } nwocg;
void nwocg_generated_init()
{
)DELIMITER";
  for (auto node : nodes) {
    node->write_init(output);
  }
  *output << R"DELIMITER(}
void nwocg_generated_step()
{
)DELIMITER";
  for (auto node : nodes) {
    node->write_generated_step(output);
  }
  *output << R"DELIMITER(}
static const nwocg_ExtPort
  ext_ports[] =
{
)DELIMITER";
  for (auto node : nodes) {
    node->write_ext_ports(output);
  }
  *output << '\t' << R"DELIMITER({ 0, 0, 0 },
};
const nwocg_ExtPort * const
 nwocg_generated_ext_ports = ext_ports;
const size_t
 nwocg_generated_ext_ports_size = sizeof(ext_ports);)DELIMITER";
}
