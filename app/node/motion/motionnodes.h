// Oliver - motion design nodes. GPL-3.0-or-later.

#ifndef MOTIONNODES_H
#define MOTIONNODES_H

#include "node/node.h"

namespace olive {

class OscillatorNode : public Node
{
  Q_OBJECT
public:
  OscillatorNode();

  NODE_DEFAULT_FUNCTIONS(OscillatorNode)

  virtual QString Name() const override { return tr("Oscillator"); }
  virtual QString id() const override { return QStringLiteral("org.oliver.oscillator"); }
  virtual QVector<CategoryID> Category() const override { return {kCategoryMath}; }
  virtual QString Description() const override { return tr("A value that moves over time: waves, or smooth random wiggle"); }

  virtual void Retranslate() override;
  virtual void Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const override;
};

class CombineVectorNode : public Node
{
  Q_OBJECT
public:
  CombineVectorNode();

  NODE_DEFAULT_FUNCTIONS(CombineVectorNode)

  virtual QString Name() const override { return tr("Combine XY"); }
  virtual QString id() const override { return QStringLiteral("org.oliver.combinevector"); }
  virtual QVector<CategoryID> Category() const override { return {kCategoryMath}; }
  virtual QString Description() const override { return tr("Joins two numbers into an X/Y value, such as a position"); }

  virtual void Retranslate() override;
  virtual void Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const override;
};

class DuplicatorNode : public Node
{
  Q_OBJECT
public:
  DuplicatorNode();

  NODE_DEFAULT_FUNCTIONS(DuplicatorNode)

  virtual QString Name() const override { return tr("Duplicator"); }
  virtual QString id() const override { return QStringLiteral("org.oliver.duplicator"); }
  virtual QVector<CategoryID> Category() const override { return {kCategoryDistort}; }
  virtual QString Description() const override { return tr("Repeats an image in a line, grid or circle"); }

  virtual void Retranslate() override;
  virtual void Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const override;
  virtual ShaderCode GetShaderCode(const ShaderRequest &request) const override;
};

class ColorAdjustNode : public Node
{
  Q_OBJECT
public:
  ColorAdjustNode();

  NODE_DEFAULT_FUNCTIONS(ColorAdjustNode)

  virtual QString Name() const override { return tr("Color Adjust"); }
  virtual QString id() const override { return QStringLiteral("org.oliver.coloradjust"); }
  virtual QVector<CategoryID> Category() const override { return {kCategoryColor}; }
  virtual QString Description() const override { return tr("Brightness, contrast, saturation and hue"); }

  virtual void Retranslate() override;
  virtual void Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const override;
  virtual ShaderCode GetShaderCode(const ShaderRequest &request) const override;
};

}

#endif // MOTIONNODES_H
