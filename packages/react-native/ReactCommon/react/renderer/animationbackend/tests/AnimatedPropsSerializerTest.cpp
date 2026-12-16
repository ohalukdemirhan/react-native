/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the
 * LICENSE file in the root directory of this source tree.
 */

#include <gtest/gtest.h>
#include <react/renderer/animationbackend/AnimatedPropsBuilder.h>
#include <react/renderer/animationbackend/AnimatedPropsSerializer.h>
#include <react/renderer/graphics/Color.h>

namespace facebook::react {

TEST(AnimatedPropsSerializerTest, packsColorsAsArgbIntegers) {
  AnimatedPropsBuilder builder;
  builder.setBackgroundColor(colorFromRGBA(0x11, 0x22, 0x33, 0x44));
  builder.setOutlineColor(colorFromRGBA(0xAA, 0xBB, 0xCC, 0xFF));

  auto packed = animationbackend::packAnimatedProps(builder.get());

  EXPECT_EQ(packed["backgroundColor"].asInt(), 0x44112233);
  EXPECT_EQ(packed["outlineColor"].asInt(), static_cast<int32_t>(0xFFAABBCC));
}

} // namespace facebook::react
