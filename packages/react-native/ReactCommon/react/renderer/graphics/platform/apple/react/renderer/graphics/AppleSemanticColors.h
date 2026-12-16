/*
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the
 * LICENSE file in the root directory of this source tree.
 */

#pragma once

#include <react/cxxstableapi/PrivateGuard.h>

#import <CoreGraphics/CoreGraphics.h>
#import <Foundation/Foundation.h>

#include <string>
#include <vector>

/*
 * Semantic color lookup shared by the Apple platforms. UIKit and AppKit name
 * the same system colors, so the lookup runs on a `Traits` type that supplies
 * the platform's color class:
 *
 *   struct Traits {
 *     using ColorType = UIColor;
 *     static Class colorClass();
 *     static ColorType *_Nullable colorNamed(NSString *name);
 *     static ColorType *colorWithRed(CGFloat red, CGFloat green, CGFloat blue, CGFloat alpha);
 *   };
 */

NS_ASSUME_NONNULL_BEGIN

namespace facebook::react::apple {

inline NSString *const kColorSuffix = @"Color";
inline NSString *const kFallbackARGBKey = @"fallback-argb";

inline NSDictionary<NSString *, NSDictionary *> *platformColorSelectors()
{
  static NSDictionary<NSString *, NSDictionary *> *dict;
  static dispatch_once_t once_token;
  dispatch_once(&once_token, ^(void) {
    dict = @{
      // https://developer.apple.com/documentation/uikit/uicolor/ui_element_colors
      // Label Colors
      @"label" : @{
        kFallbackARGBKey : @(0xFF000000) // iOS 13.0
      },
      @"secondaryLabel" : @{
        kFallbackARGBKey : @(0x993c3c43) // iOS 13.0
      },
      @"tertiaryLabel" : @{
        kFallbackARGBKey : @(0x4c3c3c43) // iOS 13.0
      },
      @"quaternaryLabel" : @{
        kFallbackARGBKey : @(0x2d3c3c43) // iOS 13.0
      },
      // Fill Colors
      @"systemFill" : @{
        kFallbackARGBKey : @(0x33787880) // iOS 13.0
      },
      @"secondarySystemFill" : @{
        kFallbackARGBKey : @(0x28787880) // iOS 13.0
      },
      @"tertiarySystemFill" : @{
        kFallbackARGBKey : @(0x1e767680) // iOS 13.0
      },
      @"quaternarySystemFill" : @{
        kFallbackARGBKey : @(0x14747480) // iOS 13.0
      },
      // Text Colors
      @"placeholderText" : @{
        kFallbackARGBKey : @(0x4c3c3c43) // iOS 13.0
      },
      // Standard Content Background Colors
      @"systemBackground" : @{
        kFallbackARGBKey : @(0xFFffffff) // iOS 13.0
      },
      @"secondarySystemBackground" : @{
        kFallbackARGBKey : @(0xFFf2f2f7) // iOS 13.0
      },
      @"tertiarySystemBackground" : @{
        kFallbackARGBKey : @(0xFFffffff) // iOS 13.0
      },
      // Grouped Content Background Colors
      @"systemGroupedBackground" : @{
        kFallbackARGBKey : @(0xFFf2f2f7) // iOS 13.0
      },
      @"secondarySystemGroupedBackground" : @{
        kFallbackARGBKey : @(0xFFffffff) // iOS 13.0
      },
      @"tertiarySystemGroupedBackground" : @{
        kFallbackARGBKey : @(0xFFf2f2f7) // iOS 13.0
      },
      // Separator Colors
      @"separator" : @{
        kFallbackARGBKey : @(0x493c3c43) // iOS 13.0
      },
      @"opaqueSeparator" : @{
        kFallbackARGBKey : @(0xFFc6c6c8) // iOS 13.0
      },
      // Link Color
      @"link" : @{
        kFallbackARGBKey : @(0xFF007aff) // iOS 13.0
      },
      // Nonadaptable Colors
      @"darkText" : @{},
      @"lightText" : @{},
      // https://developer.apple.com/documentation/uikit/uicolor/standard_colors
      // Adaptable Colors
      @"systemBlue" : @{},
      @"systemBrown" : @{
        kFallbackARGBKey : @(0xFFa2845e) // iOS 13.0
      },
      @"systemCyan" : @{},
      @"systemGreen" : @{},
      @"systemIndigo" : @{
        kFallbackARGBKey : @(0xFF5856d6) // iOS 13.0
      },
      @"systemMint" : @{},
      @"systemOrange" : @{},
      @"systemPink" : @{},
      @"systemPurple" : @{},
      @"systemRed" : @{},
      @"systemTeal" : @{},
      @"systemYellow" : @{},
      // Adaptable Gray Colors
      @"systemGray" : @{},
      @"systemGray2" : @{
        kFallbackARGBKey : @(0xFFaeaeb2) // iOS 13.0
      },
      @"systemGray3" : @{
        kFallbackARGBKey : @(0xFFc7c7cc) // iOS 13.0
      },
      @"systemGray4" : @{
        kFallbackARGBKey : @(0xFFd1d1d6) // iOS 13.0
      },
      @"systemGray5" : @{
        kFallbackARGBKey : @(0xFFe5e5ea) // iOS 13.0
      },
      @"systemGray6" : @{
        kFallbackARGBKey : @(0xFFf2f2f7) // iOS 13.0
      },
      // Transparent Color
      @"clear" : @{
        kFallbackARGBKey : @(0x00000000) // iOS 13.0
      },
    };
  });
  return dict;
}

template <typename Traits>
typename Traits::ColorType *_Nonnull colorFromHexValue(NSNumber *hexValue)
{
  NSUInteger hexIntValue = [hexValue unsignedIntegerValue];

  CGFloat red = ((CGFloat)((hexIntValue & 0xFF000000) >> 24)) / 255.0;
  CGFloat green = ((CGFloat)((hexIntValue & 0xFF0000) >> 16)) / 255.0;
  CGFloat blue = ((CGFloat)((hexIntValue & 0xFF00) >> 8)) / 255.0;
  CGFloat alpha = ((CGFloat)(hexIntValue & 0xFF)) / 255.0;

  return Traits::colorWithRed(red, green, blue, alpha);
}

template <typename Traits>
typename Traits::ColorType *_Nullable colorFromSemanticString(NSString *semanticString)
{
  NSString *platformColorString = [semanticString hasSuffix:kColorSuffix]
      ? [semanticString substringToIndex:[semanticString length] - [kColorSuffix length]]
      : semanticString;
  NSDictionary<NSString *, id> *colorInfo = platformColorSelectors()[platformColorString];
  if (colorInfo == nullptr) {
    return nil;
  }

  Class colorClass = Traits::colorClass();
  SEL objcColorSelector = NSSelectorFromString([platformColorString stringByAppendingString:kColorSuffix]);
  if (![colorClass respondsToSelector:objcColorSelector]) {
    NSNumber *fallbackRGB = colorInfo[kFallbackARGBKey];
    return fallbackRGB != nullptr ? colorFromHexValue<Traits>(fallbackRGB) : nil;
  }

  IMP imp = [colorClass methodForSelector:objcColorSelector];
  // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast): an IMP is called through its real function type.
  auto getColor = reinterpret_cast<id (*)(id, SEL)>(imp);
  id colorObject = getColor(colorClass, objcColorSelector);
  return [colorObject isKindOfClass:colorClass] ? (typename Traits::ColorType *)colorObject : nil;
}

template <typename Traits>
typename Traits::ColorType *_Nullable colorFromSemanticItemsOrNil(const std::vector<std::string> &semanticItems)
{
  for (const auto &semanticCString : semanticItems) {
    NSString *semanticNSString = [NSString stringWithCString:semanticCString.c_str() encoding:NSUTF8StringEncoding];
    if (semanticNSString == nil) {
      continue;
    }
    typename Traits::ColorType *color = Traits::colorNamed(semanticNSString);
    if (color != nil) {
      return color;
    }
    color = colorFromSemanticString<Traits>(semanticNSString);
    if (color != nil) {
      return color;
    }
  }

  return nil;
}

} // namespace facebook::react::apple

NS_ASSUME_NONNULL_END
