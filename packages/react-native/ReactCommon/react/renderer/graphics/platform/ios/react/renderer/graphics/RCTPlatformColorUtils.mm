/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the
 * LICENSE file in the root directory of this source tree.
 */

#import "RCTPlatformColorUtils.h"

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <react/renderer/graphics/AppleSemanticColors.h>
#import <react/renderer/graphics/HostPlatformColor.h>
#import <react/utils/ManagedObjectWrapper.h>

#include <string>

NS_ASSUME_NONNULL_BEGIN

namespace {

struct UIKitColorTraits {
  using ColorType = UIColor;

  static Class colorClass()
  {
    return [UIColor class];
  }

  static UIColor *_Nullable colorNamed(NSString *name)
  {
    return [UIColor colorNamed:name];
  }

  static UIColor *colorWithRed(CGFloat red, CGFloat green, CGFloat blue, CGFloat alpha)
  {
    return [UIColor colorWithRed:red green:green blue:blue alpha:alpha];
  }
};

} // namespace

static inline facebook::react::ColorComponents _ColorComponentsFromUIColor(UIColor *color)
{
  CGFloat rgba[4];
  [color getRed:&rgba[0] green:&rgba[1] blue:&rgba[2] alpha:&rgba[3]];
  return {.red = (float)rgba[0], .green = (float)rgba[1], .blue = (float)rgba[2], .alpha = (float)rgba[3]};
}

facebook::react::ColorComponents RCTPlatformColorComponentsFromSemanticItems(std::vector<std::string> &semanticItems)
{
  return _ColorComponentsFromUIColor(RCTPlatformColorFromSemanticItems(semanticItems));
}

UIColor *_Nullable RCTPlatformColorFromSemanticItemsOrNil(std::vector<std::string> &semanticItems)
{
  return facebook::react::apple::colorFromSemanticItemsOrNil<UIKitColorTraits>(semanticItems);
}

UIColor *RCTPlatformColorFromSemanticItems(std::vector<std::string> &semanticItems)
{
  // Non-null contract (e.g. for RCTPlatformColorComponentsFromSemanticItems);
  // callers needing to detect a miss use the OrNil variant.
  UIColor *uiColor = RCTPlatformColorFromSemanticItemsOrNil(semanticItems);
  return uiColor != nil ? uiColor : UIColor.clearColor;
}

UIColor *RCTPlatformColorFromColor(const facebook::react::Color &color)
{
  return (UIColor *)facebook::react::unwrapManagedObject(color.getUIColor());
}

NS_ASSUME_NONNULL_END
