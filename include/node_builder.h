#pragma once

#include <node_builder_context.h>

class InportBuilder : public INodeBuilder {
public:
  InportBuilder() {}
  virtual ~InportBuilder() {}
  virtual void interpret(NodeBuilderContext *context,
                         const Block &block) override;
};

class SumBuilder : public INodeBuilder {
public:
  SumBuilder() {}
  virtual ~SumBuilder() {}
  virtual void interpret(NodeBuilderContext *context,
                         const Block &block) override;
};

class GainBuilder : public INodeBuilder {
public:
  GainBuilder() {}
  virtual ~GainBuilder() {}
  virtual void interpret(NodeBuilderContext *context,
                         const Block &block) override;
};
class UnitDelayBuilder : public INodeBuilder {
public:
  UnitDelayBuilder() {}
  virtual ~UnitDelayBuilder() {}
  virtual void interpret(NodeBuilderContext *context,
                         const Block &block) override;
};
class OutportBuilder : public INodeBuilder {
public:
  OutportBuilder() {}
  virtual ~OutportBuilder() {}
  virtual void interpret(NodeBuilderContext *context,
                         const Block &block) override;
};
