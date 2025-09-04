#include "xml_parser.h"
class NodeBuilderContext;
class INodeBuilder {
public:
  ~INodeBuilder() {}
  virtual void interpret(NodeBuilderContext *context, const Block &block) = 0;
};
