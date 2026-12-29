// Oliver - motion design nodes. GPL-3.0-or-later.

#include "motionnodes.h"

#include <cmath>

#include "common/filefunctions.h"
#include "widget/slider/floatslider.h"

namespace olive {

#define super Node

namespace {

// Repeatable pseudo-random number in [-1, 1] for an integer step
double Hash(qint64 n, qint64 seed)
{
  quint64 x = quint64(n) * 0x9E3779B97F4A7C15ULL + quint64(seed) * 0xC2B2AE3D27D4EB4FULL;
  x ^= x >> 30;
  x *= 0xBF58476D1CE4E5B9ULL;
  x ^= x >> 27;
  return double(x >> 11) / double(1ULL << 53) * 2.0 - 1.0;
}

double SmoothNoise(double p, qint64 seed)
{
  double i = std::floor(p);
  double f = p - i;
  double a = Hash(qint64(i), seed);
  double b = Hash(qint64(i) + 1, seed);
  return a + (b - a) * f * f * (3.0 - 2.0 * f);
}

}

// ---- Oscillator ----

OscillatorNode::OscillatorNode()
{
  AddInput(QStringLiteral("wave_in"), NodeValue::kCombo, 0, InputFlags(kInputFlagNotConnectable | kInputFlagNotKeyframable));
  AddInput(QStringLiteral("freq_in"), NodeValue::kFloat, 1.0);
  AddInput(QStringLiteral("amp_in"), NodeValue::kFloat, 100.0);
  AddInput(QStringLiteral("offset_in"), NodeValue::kFloat, 0.0);
  AddInput(QStringLiteral("phase_in"), NodeValue::kFloat, 0.0);
  AddInput(QStringLiteral("seed_in"), NodeValue::kInt, 0);
}

void OscillatorNode::Retranslate()
{
  super::Retranslate();

  SetInputName(QStringLiteral("wave_in"), tr("Wave"));
  SetComboBoxStrings(QStringLiteral("wave_in"), {tr("Sine"), tr("Triangle"), tr("Square"), tr("Sawtooth"), tr("Wiggle (Noise)")});
  SetInputName(QStringLiteral("freq_in"), tr("Frequency (Hz)"));
  SetInputName(QStringLiteral("amp_in"), tr("Amplitude"));
  SetInputName(QStringLiteral("offset_in"), tr("Offset"));
  SetInputName(QStringLiteral("phase_in"), tr("Phase (cycles)"));
  SetInputName(QStringLiteral("seed_in"), tr("Wiggle Seed"));
}

void OscillatorNode::Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const
{
  double p = globals.time().in().toDouble() * value[QStringLiteral("freq_in")].toDouble()
      + value[QStringLiteral("phase_in")].toDouble();
  double frac = p - std::floor(p);
  double w;

  switch (value[QStringLiteral("wave_in")].toInt()) {
  case 1:
    w = 1.0 - 4.0 * std::abs(frac - 0.5);
    break;
  case 2:
    w = frac < 0.5 ? 1.0 : -1.0;
    break;
  case 3:
    w = 2.0 * frac - 1.0;
    break;
  case 4:
    w = SmoothNoise(p, value[QStringLiteral("seed_in")].toInt());
    break;
  default:
    w = std::sin(frac * 6.283185307179586);
    break;
  }

  table->Push(NodeValue::kFloat, value[QStringLiteral("offset_in")].toDouble() + w * value[QStringLiteral("amp_in")].toDouble(), this);
}

// ---- Combine XY ----

CombineVectorNode::CombineVectorNode()
{
  AddInput(QStringLiteral("x_in"), NodeValue::kFloat, 0.0);
  AddInput(QStringLiteral("y_in"), NodeValue::kFloat, 0.0);
}

void CombineVectorNode::Retranslate()
{
  super::Retranslate();

  SetInputName(QStringLiteral("x_in"), tr("X"));
  SetInputName(QStringLiteral("y_in"), tr("Y"));
}

void CombineVectorNode::Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const
{
  Q_UNUSED(globals)

  table->Push(NodeValue::kVec2, QVector2D(value[QStringLiteral("x_in")].toDouble(), value[QStringLiteral("y_in")].toDouble()), this);
}

// ---- Duplicator ----

DuplicatorNode::DuplicatorNode()
{
  AddInput(QStringLiteral("tex_in"), NodeValue::kTexture, InputFlags(kInputFlagNotKeyframable));
  AddInput(QStringLiteral("mode_in"), NodeValue::kCombo, 0, InputFlags(kInputFlagNotConnectable | kInputFlagNotKeyframable));
  AddInput(QStringLiteral("count_in"), NodeValue::kInt, 5);
  SetInputProperty(QStringLiteral("count_in"), QStringLiteral("min"), 1);
  SetInputProperty(QStringLiteral("count_in"), QStringLiteral("max"), 100);
  AddInput(QStringLiteral("offset_in"), NodeValue::kVec2, QVector2D(200.0, 0.0));
  AddInput(QStringLiteral("columns_in"), NodeValue::kInt, 4);
  SetInputProperty(QStringLiteral("columns_in"), QStringLiteral("min"), 1);
  AddInput(QStringLiteral("radius_in"), NodeValue::kFloat, 300.0);
  AddInput(QStringLiteral("rotation_in"), NodeValue::kFloat, 0.0);
  AddInput(QStringLiteral("scale_in"), NodeValue::kFloat, 1.0);
  SetInputProperty(QStringLiteral("scale_in"), QStringLiteral("min"), 0.01);
  SetInputProperty(QStringLiteral("scale_in"), QStringLiteral("view"), FloatSlider::kPercentage);

  SetFlag(kVideoEffect);
  SetEffectInput(QStringLiteral("tex_in"));
}

void DuplicatorNode::Retranslate()
{
  super::Retranslate();

  SetInputName(QStringLiteral("tex_in"), tr("Input"));
  SetInputName(QStringLiteral("mode_in"), tr("Layout"));
  SetComboBoxStrings(QStringLiteral("mode_in"), {tr("Line"), tr("Grid"), tr("Circle")});
  SetInputName(QStringLiteral("count_in"), tr("Copies"));
  SetInputName(QStringLiteral("offset_in"), tr("Spacing (Line/Grid)"));
  SetInputName(QStringLiteral("columns_in"), tr("Columns (Grid)"));
  SetInputName(QStringLiteral("radius_in"), tr("Radius (Circle)"));
  SetInputName(QStringLiteral("rotation_in"), tr("Rotation Per Copy"));
  SetInputName(QStringLiteral("scale_in"), tr("Scale Per Copy"));
}

ShaderCode DuplicatorNode::GetShaderCode(const ShaderRequest &request) const
{
  Q_UNUSED(request)
  return ShaderCode(FileFunctions::ReadFileAsString(QStringLiteral(":/shaders/duplicator.frag")));
}

void DuplicatorNode::Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const
{
  Q_UNUSED(globals)

  if (TexturePtr tex = value[QStringLiteral("tex_in")].toTexture()) {
    ShaderJob job(value);
    job.Insert(QStringLiteral("resolution_in"), NodeValue(NodeValue::kVec2, tex->virtual_resolution(), this));
    table->Push(NodeValue::kTexture, tex->toJob(job), this);
  }
}

// ---- Color Adjust ----

ColorAdjustNode::ColorAdjustNode()
{
  AddInput(QStringLiteral("tex_in"), NodeValue::kTexture, InputFlags(kInputFlagNotKeyframable));
  AddInput(QStringLiteral("brightness_in"), NodeValue::kFloat, 0.0);
  SetInputProperty(QStringLiteral("brightness_in"), QStringLiteral("base"), 0.01);
  for (const QString &id : {QStringLiteral("contrast_in"), QStringLiteral("saturation_in")}) {
    AddInput(id, NodeValue::kFloat, 1.0);
    SetInputProperty(id, QStringLiteral("min"), 0.0);
    SetInputProperty(id, QStringLiteral("view"), FloatSlider::kPercentage);
  }
  AddInput(QStringLiteral("hue_in"), NodeValue::kFloat, 0.0);

  SetFlag(kVideoEffect);
  SetEffectInput(QStringLiteral("tex_in"));
}

void ColorAdjustNode::Retranslate()
{
  super::Retranslate();

  SetInputName(QStringLiteral("tex_in"), tr("Input"));
  SetInputName(QStringLiteral("brightness_in"), tr("Brightness"));
  SetInputName(QStringLiteral("contrast_in"), tr("Contrast"));
  SetInputName(QStringLiteral("saturation_in"), tr("Saturation"));
  SetInputName(QStringLiteral("hue_in"), tr("Hue (degrees)"));
}

ShaderCode ColorAdjustNode::GetShaderCode(const ShaderRequest &request) const
{
  Q_UNUSED(request)
  return ShaderCode(FileFunctions::ReadFileAsString(QStringLiteral(":/shaders/coloradjust.frag")));
}

void ColorAdjustNode::Value(const NodeValueRow &value, const NodeGlobals &globals, NodeValueTable *table) const
{
  Q_UNUSED(globals)

  if (TexturePtr tex = value[QStringLiteral("tex_in")].toTexture()) {
    table->Push(NodeValue::kTexture, tex->toJob(ShaderJob(value)), this);
  }
}

}
