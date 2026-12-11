static CGRect *cs_CSController_screenBounds(CGRect *retstr, CSController *self, SEL _cmd) {
  CGRect *result; 

  result = objc_msgSend([UIScreen class], "mainScreen");
  if ( result != NULL )
  {
    objc_msgSend_stret(retstr, result, "bounds");
  }
  else
  {
    retstr->origin = CGPointZero;
    retstr->size = CGSizeZero;
  }
  return result;
}

@implementation CSMusicHelperJob

- (void)cancel {
  __sync_lock_test_and_set(&cancelled, 1);
}

- (BOOL)cancelBeforeCommit {
  int previous = __sync_val_compare_and_swap(&commitState, 0, -1);
  if (previous == 0)
    [self cancel];
  return previous <= 0;
}

- (void)dealloc {

  objc_msgSend(self->operation, "release");
  objc_msgSend(self->authorizeBlock, "release");
  objc_msgSend(self->completionBlock, "release");
  [super dealloc];
}

@end

@implementation CSPanelWindow

@end

@implementation CSExtraDimWindow

- (BOOL)_ignoresHitTest {
  return 1;
}

- (BOOL)_canBecomeKeyWindow {
  return 0;
}

- (id)hitTest:(CGPoint)a3 withEvent:(id)a4 {
  return NULL;
}

- (BOOL)pointInside:(CGPoint)a3 withEvent:(id)a4 {
  return 0;
}

- (BOOL)canBecomeKeyWindow {
  return 0;
}

@end

@implementation CSEdgePanGestureRecognizer

- (unsigned int)maximumNumberOfTouches {
  return 1;
}

- (void)setMaximumNumberOfTouches:(unsigned int)a3 {
  ;
}

- (int)edgeDirection {
  return self->_edgeDirection;
}

- (void)setEdgeDirection:(int)a3 {
  if ( self->_edgeTouch == NULL && objc_msgSend(self, "state") == NULL )
    self->_edgeDirection = a3 == 1;
}

- (int)edgeIntentForDisplacement:(CGPoint)a3 {
  float y; 
  int result; 

  y = a3.y;
  a3.y = fabs(a3.y);
  a3.x = fabs(a3.x);
  if ( self->_edgeDirection == 1 )
    y = -y;
  result = -1;
  if ( cs_lodword(a3.x) < 2139095040 && cs_lodword(a3.y) < 0x7F800000 )
  {
    if ( y > -8.0 || (float)(a3.x * 1.3f) >= (float)-y )
    {
      if ( y < 6.0 )
        return -(a3.x >= (float)-y && a3.x >= 6.0);
    }
    else
    {
      return 1;
    }
  }
  return result;
}

- (BOOL)edgeIsActive {
  return objc_msgSend(self, "state") == 1
      || objc_msgSend(self, "state") == 2;
}

- (CGPoint)edgeDisplacement {
  if (!_edgeTouch)
    return CGPointZero;
  CGPoint point = [_edgeTouch locationInView:self.view];
  return CGPointMake(point.x - _edgeOrigin.x, point.y - _edgeOrigin.y);
}

- (id)startingTouch {
  return self->_edgeTouch;
}

- (BOOL)hasUpwardIntent {
  return self->_edgeDirection == 0
      && objc_msgSend(self, "hasDirectionalIntent") != 0;
}

- (BOOL)hasDirectionalIntent {
  uint32_t v4[2]; 

  if ( self->_edgeTouch == NULL
    || objc_msgSend(self, "state") != NULL
    && objc_msgSend(self, "edgeIsActive") == 0 )
  {
    return 0;
  }
  CGPoint displacement = [self edgeDisplacement];
  return self->_ownsEdge != 0
      || [self edgeIntentForDisplacement:displacement] == 1;
}

- (CGPoint)edgeVector:(CGPoint)vector inView:(UIView *)view {
  UIView *source = self.view;
  if (!source || view == source)
    return vector;
  CGPoint origin = [source convertPoint:CGPointZero toView:view];
  CGPoint end = [source convertPoint:vector toView:view];
  return CGPointMake(end.x - origin.x, end.y - origin.y);
}

- (CGPoint)translationInView:(UIView *)view {
  return [self edgeVector:[self edgeDisplacement] inView:view];
}

- (CGPoint)velocityInView:(UIView *)view {
  if (!_edgeTouch || _edgeTouch.timestamp - _lastMovementTime > 0.1)
    return CGPointZero;
  return [self edgeVector:_edgeVelocity inView:view];
}

- (void)sampleEdgeTouch {
  if (!_edgeTouch)
    return;
  CGPoint point = [_edgeTouch locationInView:self.view];
  NSTimeInterval time = _edgeTouch.timestamp;
  NSTimeInterval elapsed = time - _lastSampleTime;
  CGFloat dx = point.x - _lastSamplePoint.x;
  CGFloat dy = point.y - _lastSamplePoint.y;
  if (isfinite(elapsed) && elapsed > 0.0001 && isfinite(dx) && isfinite(dy)) {
    if (dx != 0.0f || dy != 0.0f) {
      _edgeVelocity = CGPointMake(dx / elapsed, dy / elapsed);
      _lastMovementTime = time;
    }
  } else {
    _edgeVelocity = CGPointZero;
  }
  _lastSamplePoint = point;
  _lastSampleTime = time;
  return;
}

- (void)touchesBegan:(id)a3 withEvent:(id)a4 {
  id v6; 
  UITouch *v7; 
  id v8; 
  CGFloat v9; 
  CGFloat v10; 
  bool v11; 
  int v12; 
  CGFloat y; 
  float v15[2]; 
  [super touchesBegan:a3 withEvent:a4];
  if ( objc_msgSend(self, "state") == NULL
    || objc_msgSend(self, "edgeIsActive") != 0 )
  {
    if ( self->_edgeTouch != NULL || objc_msgSend(a3, "count") != 1 )
    {
      v11 = objc_msgSend(self, "edgeIsActive") == 0;
      v12 = 4;
      if ( v11 )
        v12 = 5;
      objc_msgSend(self, "setState:", v12);
    }
    else
    {
      v6 = objc_msgSend(a3, "anyObject");
      v7 = (UITouch *)objc_msgSend(v6, "retain");
      self->_edgeTouch = v7;
      v8 = objc_msgSend(self, "view");
      if ( v7 != NULL )
      {
        objc_msgSend_stret(v15, v7, "locationInView:", v8);
        v9 = v15[0];
        v10 = v15[1];
      }
      else
      {
        v9 = 0.0;
        v10 = 0.0;
      }
      self->_edgeOrigin.x = v9;
      self->_edgeOrigin.y = v10;
      self->_lastSamplePoint.x = v9;
      self->_lastSamplePoint.y = v10;
      self->_lastSampleTime = self->_edgeTouch.timestamp;
      self->_lastMovementTime = self->_lastSampleTime;
      y = CGPointZero.y;
      self->_edgeVelocity.x = CGPointZero.x;
      self->_edgeVelocity.y = y;
    }
  }
}

- (void)touchesMoved:(id)a3 withEvent:(id)a4 {
  id v6; 
  uint32_t v7[2]; 
  [super touchesMoved:a3 withEvent:a4];
  if ( self->_edgeTouch != NULL
    && objc_msgSend(a3, "containsObject:", self->_edgeTouch) != NULL
    && (objc_msgSend(self, "state") == NULL
     || objc_msgSend(self, "edgeIsActive") != 0) )
  {
    objc_msgSend(self, "sampleEdgeTouch");
    CGPoint displacement = [self edgeDisplacement];
    if ( objc_msgSend(self, "state") != NULL )
    {
      objc_msgSend(self, "setState:", 2);
    }
    else
    {
      v6 = [self edgeIntentForDisplacement:displacement];
      if ( (int)v6 < 0 )
      {
        objc_msgSend(self, "setState:", 5);
      }
      else if ( v6 != NULL )
      {
        self->_ownsEdge = 1;
        objc_msgSend(self, "setState:", 1);
      }
    }
  }
}

- (void)touchesEnded:(id)a3 withEvent:(id)a4 {
  [super touchesEnded:a3 withEvent:a4];
  if ( self->_edgeTouch != NULL && objc_msgSend(a3, "containsObject:", self->_edgeTouch) != NULL )
  {
    objc_msgSend(self, "sampleEdgeTouch");
    if ( objc_msgSend(self, "edgeIsActive") != 0 )
    {
      objc_msgSend(self, "setState:", 3);
    }
    else if ( objc_msgSend(self, "state") == NULL )
    {
      objc_msgSend(self, "setState:", 5);
    }
  }
}

- (void)touchesCancelled:(id)a3 withEvent:(id)a4 {
  [super touchesCancelled:a3 withEvent:a4];
  if ( self->_edgeTouch != NULL && objc_msgSend(a3, "containsObject:", self->_edgeTouch) != NULL )
  {
    if ( objc_msgSend(self, "edgeIsActive") != 0 )
    {
      objc_msgSend(self, "setState:", 4);
    }
    else if ( objc_msgSend(self, "state") == NULL )
    {
      objc_msgSend(self, "setState:", 5);
    }
  }
}

- (BOOL)canPreventGestureRecognizer:(id)a3 {
  if ( self->_edgeTouch == NULL || self->_ownsEdge == 0 )
    return 0;
  if ( objc_msgSend(self, "state") != NULL )
    return objc_msgSend(self, "edgeIsActive") != 0;
  return 1;
}

- (BOOL)canBePreventedByGestureRecognizer:(id)a3 {
  if ( self->_edgeTouch == NULL )
    return 1;
  if ( objc_msgSend(self, "state") != NULL )
    return objc_msgSend(self, "edgeIsActive") == 0;
  return 0;
}

- (void)reset {
  CGFloat y; 
  CGFloat v4; 
  CGFloat v5; 

  objc_msgSend(self->_edgeTouch, "release");
  self->_edgeTouch = NULL;
  self->_ownsEdge = 0;
  y = CGPointZero.y;
  self->_edgeOrigin.x = CGPointZero.x;
  self->_edgeOrigin.y = y;
  v4 = CGPointZero.y;
  self->_lastSamplePoint.x = CGPointZero.x;
  self->_lastSamplePoint.y = v4;
  v5 = CGPointZero.y;
  self->_edgeVelocity.x = CGPointZero.x;
  self->_edgeVelocity.y = v5;
  self->_lastSampleTime = 0.0;
  self->_lastMovementTime = 0.0;
  [super reset];
}

- (void)dealloc {

  objc_msgSend(self->_edgeTouch, "release");
  [super dealloc];
}

@end

@implementation CSHomeNotificationCenter

- (void)attachToWindow:(id)a3 {
  CSEdgePanGestureRecognizer *v5; 
  CSEdgePanGestureRecognizer *v6; 
  CSEdgePanGestureRecognizer *v7; 

  if ( a3 != NULL && objc_getAssociatedObject(a3, &dword_2BED0) == NULL )
  {
    v5 = objc_msgSend([CSEdgePanGestureRecognizer class], "alloc");
    v6 = objc_msgSend(v5, "initWithTarget:action:", self, @selector(handleDown:));
    v7 = objc_msgSend(v6, "autorelease");
    objc_msgSend(v7, "setEdgeDirection:", 1);
    objc_msgSend(v7, "setCancelsTouchesInView:", 1);
    objc_msgSend(v7, "setDelaysTouchesBegan:", 0);
    objc_msgSend(v7, "setDelaysTouchesEnded:", 0);
    objc_msgSend(v7, "setDelegate:", self);
    objc_msgSend(a3, "addGestureRecognizer:", v7);
    objc_setAssociatedObject(a3, &dword_2BED0, v7, 1);
  }
}

- (BOOL)gestureRecognizer:(id)a3 shouldReceiveTouch:(id)a4 {
  if ( objc_msgSend(a3, "state") == 1
    || objc_msgSend(a3, "state") == 2 )
  {
    return 1;
  }
  else
  {
    return sub_4F4C(a4, 0);
  }
}

- (BOOL)gestureRecognizerShouldBegin:(id)a3 {
  id v4; 
  char v5; 

  v4 = objc_msgSend(a3, "startingTouch");
  v5 = 0;
  if ( sub_4F4C(v4, 0) != 0 )
    return objc_msgSend(a3, "hasDirectionalIntent") != NULL;
  return v5;
}

- (BOOL)gestureRecognizer:(id)a3 shouldRecognizeSimultaneouslyWithGestureRecognizer:(id)a4 {
  return 0;
}

- (void)handleDown:(id)a3 {
  id v4; 
  id v5; 
  Class Class; 
  id v7; 

  if ( objc_msgSend(a3, "state") == 1 )
  {
    v4 = objc_msgSend(a3, "startingTouch");
    if ( sub_4F4C(v4, 0) != 0 )
    {
      Class = objc_getClass("SBBulletinListController");
      if ( cs_responds(Class, "sharedInstance") != NULL )
        v5 = objc_msgSend(Class, "performSelector:", @selector(sharedInstance));
      else
        v5 = NULL;
      v7 = v5;
      if ( cs_responds(v5, "showListViewAnimated:") != NULL )
        objc_msgSend(v7, "showListViewAnimated:", 1);
    }
  }
}

+ (id)shared {
  id v2; 
  id v3; 

  v2 = (id)dword_2BECC;
  if ( dword_2BECC == 0 )
  {
    v3 = objc_msgSend(self, "alloc");
    v2 = objc_msgSend(v3, "init");
    dword_2BECC = (int)v2;
  }
  return v2;
}

@end

@implementation CSPanelView

- (void)drawRect:(CGRect)rect {
  CGColorSpaceRef DeviceRGB; 
  UIColor *v4; 
  CGColorRef v5; 
  UIColor *v6; 
  CGColorRef v7; 
  UIColor *v8; 
  CGColorRef v9; 
  NSArray *v10; 
  CGGradientRef v11; 
  CGFloat v12; 
  UIColor *v13; 
  CGColorRef v14; 
  UIColor *v15; 
  CGColorRef v16; 
  UIColor *v17; 
  CGColorRef v18; 
  CGPoint endPoint; 
  CGContextRef c; 
  long long v22; 
  long long v23; 
  CGFloat locations[2]; 
  int v25; 
  CGRect endPointa; 
  CGRect endPointb; 
  CGRect endPointc; 

  c = UIGraphicsGetCurrentContext();
  DeviceRGB = CGColorSpaceCreateDeviceRGB();
  v4 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 1065353216, 1036160860);
  v5 = objc_msgSend(v4, "CGColor");
  v6 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 0, 1036831949);
  v7 = objc_msgSend(v6, "CGColor");
  v8 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 0, 1054280253);
  v9 = objc_msgSend(v8, "CGColor");
  v10 = objc_msgSend([NSArray class], "arrayWithObjects:", v5, v7, v9, 0);
  v25 = 1065353216;
  *(uint64_t *)locations = 0x3EF5C28F00000000LL;
  v11 = CGGradientCreateWithColors(DeviceRGB, (CFArrayRef)v10, locations);
  if ( self != NULL )
  {
    objc_msgSend_stret(&v22, self, "bounds");
    v12 = *((float *)&v23 + 1);
  }
  else
  {
    v22 = 0;
    v23 = 0;
    v12 = 0.0;
  }
  endPoint.x = 0.0;
  endPoint.y = v12;
  CGContextDrawLinearGradient(c, v11, CGPointZero, endPoint, 0);
  CGGradientRelease(v11);
  CGColorSpaceRelease(DeviceRGB);
  v13 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 0, 1062333317);
  v14 = objc_msgSend(v13, "CGColor");
  CGContextSetFillColorWithColor(c, v14);
  endPointa.origin.x = 0.0;
  endPointa.origin.y = 0.0;
  endPointa.size.height = 1.0;
  endPointa.size.width = rect.size.width;
  CGContextFillRect(c, endPointa);
  v15 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 1065353216, 1051931443);
  v16 = objc_msgSend(v15, "CGColor");
  CGContextSetFillColorWithColor(c, v16);
  endPointb.origin.x = 0.0;
  endPointb.origin.y = 1.0;
  endPointb.size.width = rect.size.width;
  endPointb.size.height = 1.0;
  CGContextFillRect(c, endPointb);
  v17 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 1065353216, 1036831949);
  v18 = objc_msgSend(v17, "CGColor");
  CGContextSetFillColorWithColor(c, v18);
  endPointc.origin.x = 0.0;
  endPointc.origin.y = 2.0;
  endPointc.size.width = rect.size.width;
  endPointc.size.height = 1.0;
  CGContextFillRect(c, endPointc);
}

@end

@implementation CSToggleScrollView

- (BOOL)touchesShouldCancelInContentView:(id)a3 {
  return 1;
}

@end

@implementation CSInsetView

- (void)drawRect:(CGRect)a3 {
  CGContextRef CurrentContext; 
  CGFloat height; 
  UIBezierPath *v7; 
  UIColor *v8; 
  UIColor *v9; 
  CGColorRef color; 
  CGSize v11; 
  UIBezierPath *v12; 
  UIColor *v13; 
  CGRect v14; 
  CGRect v15; 
  CGRect rect; 

  CurrentContext = UIGraphicsGetCurrentContext();
  if ( self != NULL )
  {
    objc_msgSend_stret(&v14, self, "bounds");
    height = v14.size.height;
    rect.origin = v14.origin;
    rect.size.width = v14.size.width;
  }
  else
  {
    rect.size.width = 0.0;
    rect.origin.y = 0.0;
    rect.origin.x = 0.0;
    memset(&v14, 0, sizeof(v14));
    height = 0.0;
  }
  rect.size.height = height;
  v15 = CGRectInset(rect, 0.5, 0.5);
  v7 = objc_msgSend([UIBezierPath class], "bezierPathWithRoundedRect:cornerRadius:", v15.origin.x, v15.origin.y, v15.size.width, v15.size.height, 1090519040);
  v8 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 0, 1050253722);
  objc_msgSend(v8, "setFill");
  objc_msgSend(v7, "fill");
  CGContextSaveGState(CurrentContext);
  objc_msgSend(v7, "addClip");
  v9 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 0, 1063339950);
  color = objc_msgSend(v9, "CGColor");
  v11.width = 0.0;
  v11.height = 1.5;
  CGContextSetShadowWithColor(CurrentContext, v11, 4.0, color);
  v14 = CGRectInset(v15, -12.0, -12.0);
  v12 = objc_msgSend([UIBezierPath class], "bezierPathWithRect:", v14.origin.x, v14.origin.y, v14.size.width, v14.size.height);
  objc_msgSend(v12, "appendPath:", v7);
  objc_msgSend(v12, "setUsesEvenOddFillRule:", 1);
  v13 = objc_msgSend([UIColor class], "blackColor");
  objc_msgSend(v13, "setFill");
  objc_msgSend(v12, "fill");
  CGContextRestoreGState(CurrentContext);
}

@end

@implementation CSController

- (CGRect)screenBounds {
	CGRect _r;
	cs_CSController_screenBounds(&_r, self, _cmd);
	return _r;
}

- (BOOL)isOpen {
  return self->_open != 0 || self->_localDragging != 0 || self->_remoteDragging != 0;
}

- (BOOL)hasEmbeddedTorchBoostSlider {
  char result; 
  NSDictionary *v3; 
  NSDictionary *v4; 
  id v5; 
  id v6; 
  size_t v7; 
  char __s1[68]; 

  if ( self->_torchLevelRow == NULL )
    return 0;
  if ( byte_2BF24 != 1 )
  {
    memset(__s1, 0, 64);
    v7 = 63;
    if ( sysctlbyname("hw.machine", __s1, &v7, NULL, 0) != 0 )
    {
      objc_msgSend([NSDictionary class], "dictionaryWithContentsOfFile:", @"/System/Library/CoreServices/SystemVersion.plist");
    }
    else
    {
      v3 = objc_msgSend([NSDictionary class], "dictionaryWithContentsOfFile:", @"/System/Library/CoreServices/SystemVersion.plist");
      if ( strcmp(__s1, "iPhone5,2") == 0 )
      {
        v4 = v3;
        v5 = objc_msgSend(v3, "objectForKey:", @"ProductBuildVersion");
        if ( objc_msgSend(v5, "isEqualToString:", @"10B350") != NULL )
        {
          v6 = objc_msgSend(v4, "objectForKey:", @"ProductVersion");
          result = objc_msgSend(v6, "isEqualToString:", @"6.1.4") != NULL;
          goto LABEL_11;
        }
      }
    }
    result = 0;
LABEL_11:
    byte_2BF24 = 1;
    byte_2BF25 = result;
    return result;
  }
  result = byte_2BF25;
  if ( byte_2BF25 != 0 )
    return 1;
  return result;
}

- (void)updateTorchLevelCaption {
  NSString *v3; 
  int torchSliderLevel; 
  CFStringRef v5; 

  v3 = objc_msgSend([NSString class], "stringWithFormat:", @"%d", self->_torchSliderLevel);
  objc_msgSend(self->_torchLevelLabel, "setText:", v3);
  torchSliderLevel = self->_torchSliderLevel;
  if ( torchSliderLevel == 3 )
  {
    v5 = @"3, Stock";
  }
  else if ( torchSliderLevel == 4 )
  {
    v5 = @"4, Boost";
  }
  else
  {
    v5 = objc_msgSend(self->_torchLevelLabel, "text");
  }
  objc_msgSend(self->_torchLevelSlider, "setAccessibilityValue:", v5);
}

- (void)torchLevelChanged:(id)a3 {
  id v5; 
  int v6; 
  NSMutableDictionary *v7; 
  NSNumber *v8; 
  NSString *v9; 
  const char *v10; 

  objc_msgSend(self, "keepAwake");
  if ( objc_msgSend(self, "hasEmbeddedTorchBoostSlider") != 0 )
  {
    v5 = objc_msgSend(a3, "value");
    v6 = lroundf(*(float *)&v5);
    if ( v6 <= 1 )
      v6 = 1;
    if ( v6 >= 4 )
      v6 = 4;
    if ( v6 != self->_torchSliderLevel )
    {
      v7 = objc_msgSend([NSMutableDictionary class], "dictionaryWithContentsOfFile:", @"/var/mobile/Library/Preferences/com.controlsix.torchboost.plist");
      if ( v7 == NULL )
        v7 = (NSMutableDictionary *)objc_msgSend([NSMutableDictionary class], "dictionary");
      v8 = objc_msgSend([NSNumber class], "numberWithInt:", v6);
      objc_msgSend(v7, "setObject:forKey:", v8, @"Level");
      if ( objc_msgSend(v7, "writeToFile:atomically:", @"/var/mobile/Library/Preferences/com.controlsix.torchboost.plist", 1) != NULL )
      {
        self->_torchSliderLevel = v6;
        objc_msgSend(self, "updateTorchLevelCaption");
        v9 = objc_msgSend([NSString class], "stringWithFormat:", @"com.controlsix.torchboost/level%d", v6);
        v10 = objc_msgSend(v9, "UTF8String");
        notify_post(v10);
      }
      else
      {
        objc_msgSend(a3, "setValue:", (float)self->_torchSliderLevel);
      }
    }
  }
}

- (void)torchLevelEnded:(id)a3 {
  objc_msgSend(a3, "setValue:animated:", (float)self->_torchSliderLevel, 1);
}

- (void)refreshTorchLevelRow {
  long long v2; 
  long long v3; 
  long long v4; 
  NSDictionary *v6; 
  id v7; 
  id v8; 
  int v9; 
  UISlider *torchLevelSlider; 
  float v11; 
  float v12; 
  float v13; 
  float v14; 
  float v15; 
  float panelHeight; 
  float v17; 
  int open; 
  float v19; 
  UIView *torchLevelRow; 
  float v21; 
  Block_layout_5E2C v22; 
  float v23[7]; 
  char v24; 
  uint8_t v25[12]; 
  float v26; 
  long long v27; 
  long long v28; 
  long long v29; 

  v27 = v2;
  v28 = v3;
  v29 = v4;
  if ( self->_torchLevelRow != NULL
    && self->_localDragging == 0
    && self->_remoteDragging == 0
    && (self->_open != 0 || objc_msgSend(self->_window, "isHidden") != NULL) )
  {
    if ( objc_msgSend(self, "hasEmbeddedTorchBoostSlider") != 0
      && (self->_torchRequestedOn != 0 || self->_fallbackTorchOn != 0) )
    {
      if ( objc_msgSend(self->_torchLevelSlider, "isTracking") == NULL )
      {
        v6 = objc_msgSend([NSDictionary class], "dictionaryWithContentsOfFile:", @"/var/mobile/Library/Preferences/com.controlsix.torchboost.plist");
        v7 = objc_msgSend(v6, "objectForKey:", @"Level");
        if ( v7 != NULL )
        {
          v8 = objc_msgSend(v7, "intValue");
          if ( (int)v8 <= 1 )
            v8 = (id)((void*)1);
          if ( (int)v8 >= 4 )
            v8 = (id)((void*)4);
        }
        else
        {
          v8 = (id)((void*)3);
        }
        torchLevelSlider = self->_torchLevelSlider;
        self->_torchSliderLevel = (int)v8;
        objc_msgSend(torchLevelSlider, "setValue:", (float)(unsigned int)v8);
        objc_msgSend(self, "updateTorchLevelCaption");
      }
      v9 = 1;
    }
    else
    {
      v9 = 0;
    }
    if ( v9 != self->_torchLevelRowShown )
    {
      v11 = cs_coerce_float(objc_msgSend(self, "adaptiveBasePanelHeight"));
      objc_msgSend_stret(v25, self, "screenBounds");
      v12 = 0.0;
      v13 = v11;
      v14 = 0.0;
      if ( (float)((float)(v26 + -20.0) - v11) > 0.0 )
        v14 = (float)(v26 + -20.0) - v11;
      if ( v14 > 40.0 )
        v14 = 40.0;
      if ( v14 < 32.0 )
        v9 = 0;
      if ( v9 != (unsigned char)self->_torchLevelRowShown )
      {
        if ( v9 == 0 )
          v14 = 0.0;
        v15 = v11 + v14;
        panelHeight = self->_panelHeight;
        v17 = cs_coerce_float(objc_msgSend(self, "visible"));
        open = (unsigned char)self->_open;
        self->_torchLevelRowShown = v9;
        v19 = cs_coerce_float(
                objc_msgSend(self, "settingsExpansionForBaseHeight:", (float)(v13 + v14)));
        torchLevelRow = self->_torchLevelRow;
        self->_panelHeight = v15 + v19;
        objc_msgSend(torchLevelRow, "setHidden:", 0);
        objc_msgSend(self->_torchLevelRow, "setUserInteractionEnabled:", v9);
        v21 = self->_panelHeight;
        if ( v17 >= (float)(panelHeight + -1.0) && open != 0 )
        {
          v12 = self->_panelHeight;
        }
        else
        {
          if ( (float)((float)(v17 / panelHeight) * v21) > 0.0 )
            v12 = (float)(v17 / panelHeight) * v21;
          if ( v21 < v12 )
            v12 = self->_panelHeight;
        }
        v24 = v9;
        cs_lodword(v23[4]) = &dword_282B8;
        cs_lodword(v23[5]) = self;
        v23[2] = 0.0;
        cs_lodword(v23[3]) = sub_5E94;
        v23[1] = -32.0;
        v23[6] = v12;
        cs_lodword(v23[0]) = _NSConcreteStackBlock;
        if ( v17 >= (float)(panelHeight + -1.0) && open != 0 )
        {
          v22.isa = _NSConcreteStackBlock;
          v22.flags = -1040187392;
          v22.invoke = sub_60AA;
          v22.descriptor = &stru_282D0;
          v22.lvar1 = self;
          v22.reserved = 0;
          objc_msgSend([UIView class], "animateWithDuration:delay:options:animations:completion:", -1030792151, 1070344437, 0, 0, 6, v23, &v22);
        }
        else
        {
          sub_5E94((int)v23);
          objc_msgSend(self->_torchLevelRow, "setHidden:", v9 ^ 1);
        }
      }
    }
  }
}

- (void)restoreRespringMediaWithAttemptsRemaining:(unsigned int)a3 {
  long long v3; 
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  long long v8; 
  long long v9; 
  long long v10; 
  NSDictionary *v11; 
  id v12; 
  id v13; 
  int v14; 
  NSDate *v16; 
  int v18; 
  long long v19; 
  double v20; 
  MPMediaItem *v21; 
  MPMediaPropertyPredicate *v22; 
  NSArray *v23; 
  id v24; 
  id v25; 
  double v26; 
  unsigned int v27; 
  double v28; 
  double v29; 
  id v30; 
  double v31; 
  double v32; 
  double v33; 
  bool v34; 
  char **v35; 
  MPMediaItem *v36; 
  id v37; 
  NSFileManager *v38; 
  dispatch_time_t v39; 
  id v40; 
  MPMediaQuery *v41; 
  id v42; 
  MPMusicPlayerController *v43; 
  NSDictionary *v44; 
  id v45; 
  id v46; 
  uint32_t block[7]; 
  CSController *v48; 
  unsigned int v49; 
  long long v50; 
  long long v51; 
  long long v52; 
  long long v53; 
  long long v54; 
  long long v55; 
  long long v56; 
  long long v57; 
  double v58; 
  double v59; 

  v50 = v3;
  v51 = v4;
  v52 = v5;
  v53 = v6;
  v54 = v7;
  v55 = v8;
  v56 = v9;
  v57 = v10;
  v49 = a3;
  v48 = self;
  v11 = objc_msgSend([NSDictionary class], "dictionaryWithContentsOfFile:", @"/var/mobile/Library/Preferences/com.controlsix.ios6.respring-media.plist");
  v12 = objc_msgSend(v11, "objectForKey:", @"persistentID");
  v44 = v11;
  v13 = objc_msgSend(v11, "objectForKey:", @"created");
  cs_lodword(v58) = objc_msgSend(v13, "doubleValue");
  cs_hidword(v58) = v14;
  v16 = objc_msgSend([NSDate class], "date");
  cs_lodword(v59) = objc_msgSend(v16, "timeIntervalSince1970");
  cs_hidword(v59) = v18;
  v46 = v12;
  if ( objc_msgSend(v12, "respondsToSelector:", @selector(unsignedLongLongValue)) == NULL )
    goto LABEL_36;
  cs_lodword(v19) = objc_msgSend(v12, "unsignedLongLongValue");
  if ( v19 == 0 )
    goto LABEL_36;
  v20 = v59 - v58;
  if ( (cs_hidword(v20) & 0x7FFFFFFFu) > 0x7FEFFFFF || v20 < 0.0 || v20 > 120.0 )
    goto LABEL_36;
  v43 = objc_msgSend([MPMusicPlayerController class], "iPodMusicPlayer");
  v21 = objc_msgSend(v43, "nowPlayingItem");
  v40 = sub_6620(v21);
  v42 = objc_msgSend(v40, "isEqualToNumber:", v12);
  if ( objc_msgSend(v40, "isEqualToNumber:", v12) != NULL )
  {
    if ( objc_msgSend(v43, "nowPlayingItem") == NULL )
      goto LABEL_35;
  }
  else
  {
    v41 = objc_msgSend([MPMediaQuery class], "songsQuery");
    v22 = objc_msgSend([MPMediaPropertyPredicate class], "predicateWithValue:forProperty:", v12, MPMediaItemPropertyPersistentID);
    objc_msgSend(v41, "addFilterPredicate:", v22);
    v23 = objc_msgSend(v41, "items");
    v24 = objc_msgSend(v23, "lastObject");
    if ( v24 == NULL )
      goto LABEL_35;
    objc_msgSend(v43, "setNowPlayingItem:", v24);
  }
  v25 = objc_msgSend(v44, "objectForKey:", @"elapsed");
  cs_lodword(v26) = objc_msgSend(v25, "doubleValue");
  LOWORD(v27) = 0;
  v28 = v26;
  v29 = 0.0;
  if ( __builtin_signbit(v26) )
    v28 = 0.0;
  HIWORD(v27) = 32736;
  if ( (cs_hidword(v26) & 0x7FFFFFFFu) - 0x100000 < v27 )
    v29 = v28;
  if ( !__CFSUB__((unsigned long long)(*(uint64_t *)&v26 - 1LL) >> 32, 0xFFFFF, cs_lodword(v26) == 0) )
    v29 = v26;
  if ( (cs_lodword(v26) | cs_hidword(v26) & 0x7FFFFFFF) == 0 )
    v29 = v26;
  v30 = objc_msgSend(v44, "objectForKey:", @"playing");
  v45 = objc_msgSend(v30, "boolValue");
  v31 = 0.0;
  if ( v20 > 0.0 )
    v31 = v59 - v58;
  if ( v45 == NULL )
    v31 = 0.0;
  cs_lodword(v32) = objc_msgSend(v43, "currentPlaybackTime");
  v33 = v29 + v31;
  if ( v42 == NULL || (cs_hidword(v32) & 0x7FFFFFFFu) > 0x7FEFFFFF || fabs(v32 - v33) > 4.0 )
    objc_msgSend(v43, "setCurrentPlaybackTime:", v33);
  v34 = v49 == 20;
  if ( v49 != 20 )
    v34 = v42 == NULL;
  if ( v34 )
  {
    v35 = sel_registerName("play");
    if ( v45 == NULL )
      v35 = sel_registerName("pause");
    objc_msgSend(v43, v35);
  }
  v36 = objc_msgSend(v43, "nowPlayingItem");
  v37 = sub_6620(v36);
  objc_msgSend(v37, "isEqualToNumber:", v46);
LABEL_35:
  if ( v49 <= 1 )
  {
LABEL_36:
    v38 = objc_msgSend([NSFileManager class], "defaultManager");
    objc_msgSend(v38, "removeItemAtPath:error:", @"/var/mobile/Library/Preferences/com.controlsix.ios6.respring-media.plist", 0);
    return;
  }
  v39 = dispatch_time(0, 500000000);
  block[4] = &stru_282E8;
  block[2] = 0;
  block[3] = sub_66A4;
  block[0] = _NSConcreteStackBlock;
  block[1] = -1040187392;
  block[5] = v48;
  block[6] = v49;
  dispatch_after(v39, &_dispatch_main_q, (dispatch_block_t)block);
}

- (void)restoreRespringMediaIfNeeded {
  NSFileManager *v3; 

  v3 = objc_msgSend([NSFileManager class], "defaultManager");
  if ( objc_msgSend(v3, "fileExistsAtPath:", @"/var/mobile/Library/Preferences/com.controlsix.ios6.respring-media.plist") )
  {
    objc_msgSend(self, "restoreRespringMediaWithAttemptsRemaining:", 20);
  }
}

- (void)setExtraDimmingVisible:(BOOL)a3 {
  CSExtraDimWindow *v4; 
  CSExtraDimWindow *v5; 
  CSPanelWindow *window; 
  float v7; 
  CSExtraDimWindow *v8; 
  CSExtraDimWindow *v9; 
  UIColor *v10; 
  UIView *v11; 
  CSExtraDimWindow *extraDimWindow; 
  UIView *v13; 
  UIView *v14; 
  UIColor *v15; 
  uint32_t v16[6]; 
  long long v17; 
  long long v18; 

  if ( a3 != 0 )
  {
    if ( sub_69CC() && self->_extraDimWindow == NULL )
    {
      v4 = objc_msgSend([CSExtraDimWindow class], "alloc");
      objc_msgSend_stret(&v17, self, "screenBounds");
      v5 = objc_msgSend(v4, "initWithFrame:", v17, v18);
      window = self->_window;
      self->_extraDimWindow = v5;
      if ( window != NULL )
      {
        v7 = cs_coerce_float(objc_msgSend(window, "windowLevel"));
        objc_msgSend(self->_extraDimWindow, "setWindowLevel:", (float)(v7 + 0.5));
      }
      else
      {
        objc_msgSend(v5, "setWindowLevel:", 1157822464);
      }
      v10 = objc_msgSend([UIColor class], "clearColor");
      objc_msgSend(self->_extraDimWindow, "setBackgroundColor:", v10);
      objc_msgSend(self->_extraDimWindow, "setOpaque:", 0);
      objc_msgSend(self->_extraDimWindow, "setUserInteractionEnabled:", 0);
      v11 = objc_msgSend([UIView class], "alloc");
      extraDimWindow = self->_extraDimWindow;
      v13 = v11;
      if ( extraDimWindow != NULL )
      {
        objc_msgSend_stret(&v17, extraDimWindow, "bounds");
        v14 = objc_msgSend(v13, "initWithFrame:", v17, v18);
      }
      else
      {
        v17 = 0;
        v18 = 0;
        v14 = objc_msgSend(v11, "initWithFrame:", 0, 0, 0, 0);
      }
      self->_extraDimView = v14;
      objc_msgSend(v14, "setAutoresizingMask:", 18);
      v15 = objc_msgSend([UIColor class], "blackColor");
      objc_msgSend(self->_extraDimView, "setBackgroundColor:", v15);
      objc_msgSend(self->_extraDimView, "setUserInteractionEnabled:", 0);
      objc_msgSend(self->_extraDimView, "setAlpha:", 0);
      objc_msgSend(self->_extraDimWindow, "addSubview:", self->_extraDimView);
      objc_msgSend(self->_extraDimWindow, "setHidden:", 0);
      v16[2] = 0;
      v16[3] = sub_6A40;
      v16[4] = &dword_28300;
      v16[5] = self;
      v16[0] = _NSConcreteStackBlock;
      v16[1] = -1040187392;
      objc_msgSend([UIView class], "animateWithDuration:animations:", -1717986918, 1070176665, v16);
    }
  }
  else
  {
    v8 = self->_extraDimWindow;
    if ( v8 != NULL )
    {
      objc_msgSend(v8, "setHidden:", 1);
      objc_msgSend(self->_extraDimView, "removeFromSuperview");
      objc_msgSend(self->_extraDimView, "release");
      v9 = self->_extraDimWindow;
      self->_extraDimView = NULL;
      objc_msgSend(v9, "release");
      self->_extraDimWindow = NULL;
    }
  }
}

- (void)disableExtraDimmingForSchedule {
  UIAlertView *extraDimAlert; 
  id v4; 

  if ( self->_extraDimPromptVisible != 0 )
  {
    extraDimAlert = self->_extraDimAlert;
    self->_extraDimPromptVisible = 0;
    self->_extraDimAlert = NULL;
    if ( extraDimAlert != NULL )
    {
      v4 = objc_msgSend(extraDimAlert, "cancelButtonIndex");
      objc_msgSend(extraDimAlert, "dismissWithClickedButtonIndex:animated:", v4, 1);
    }
  }
  if ( self->_extraDimEnabled != 0 || self->_extraDimWindow != NULL )
  {
    self->_extraDimEnabled = 0;
    CFPreferencesSetAppValue(@"ExtraDimEnabled", kCFBooleanFalse, @"com.controlsix.ios6");
    CFPreferencesAppSynchronize(@"com.controlsix.ios6");
    objc_msgSend(self, "setExtraDimmingVisible:", 0);
  }
}

- (void)enforceExtraDimSchedule {
  if ( !sub_69CC() )
    objc_msgSend(self, "disableExtraDimmingForSchedule");
}

- (void)scheduleNextExtraDimBoundary {
  [_extraDimScheduleTimer invalidate];
  [_extraDimScheduleTimer release];
  _extraDimScheduleTimer = nil;
  NSCalendar *calendar = [NSCalendar currentCalendar];
  NSDateComponents *date = [calendar components:NSYearCalendarUnit | NSMonthCalendarUnit |
    NSDayCalendarUnit | NSHourCalendarUnit | NSMinuteCalendarUnit | NSSecondCalendarUnit fromDate:[NSDate date]];
  NSInteger hour = [date hour];
  [date setHour:hour < 6 || hour >= 21 ? 6 : 21];
  [date setMinute:0];
  [date setSecond:0];
  NSDate *boundary = [calendar dateFromComponents:date];
  if (hour >= 21 && boundary) {
    NSDateComponents *day = [[[NSDateComponents alloc] init] autorelease];
    [day setDay:1];
    boundary = [calendar dateByAddingComponents:day toDate:boundary options:0];
  }
  if (boundary) {
    _extraDimScheduleTimer = [[NSTimer alloc] initWithFireDate:boundary interval:0.0 target:self
      selector:@selector(extraDimBoundaryReached:) userInfo:nil repeats:NO];
    [[NSRunLoop mainRunLoop] addTimer:_extraDimScheduleTimer forMode:NSRunLoopCommonModes];
  }
  return;
}

- (void)extraDimBoundaryReached:(id)a3 {
  NSTimer *extraDimScheduleTimer; 

  extraDimScheduleTimer = self->_extraDimScheduleTimer;
  if ( extraDimScheduleTimer == a3 )
  {
    objc_msgSend(extraDimScheduleTimer, "release");
    self->_extraDimScheduleTimer = NULL;
  }
  objc_msgSend(self, "enforceExtraDimSchedule");
  if ( sub_69CC() )
    self->_brightnessMinimumPromptArmed = 1;
  objc_msgSend(self, "scheduleNextExtraDimBoundary");
}

- (void)extraDimClockChanged:(id)a3 {
  objc_msgSend(self, "enforceExtraDimSchedule");
  if ( sub_69CC() )
    self->_brightnessMinimumPromptArmed = 1;
  objc_msgSend(self, "scheduleNextExtraDimBoundary");
}

- (float)desiredPanelWidthForScreen:(CGRect)a3 {
  UIDevice *v3; 
  UIDevice *v4; 

  v3 = objc_msgSend([UIDevice class], "currentDevice");
  if ( objc_msgSend(v3, "respondsToSelector:", @selector(userInterfaceIdiom)) != NULL
    && (v4 = objc_msgSend([UIDevice class], "currentDevice"),
        (char *)objc_msgSend(v4, "userInterfaceIdiom") == 1) )
  {
    return floorf(a3.size.width * 0.5);
  }
  else
  {
    return a3.size.width;
  }
}

- (float)desiredPanelHeight {
  float v2; 
  float v3; 
  float v4; 
  float v6[4]; 

  if ( self != NULL )
  {
    objc_msgSend_stret(v6, self, "screenBounds");
    v2 = v6[2];
    v3 = v6[3];
  }
  else
  {
    v3 = 0.0;
    v2 = 0.0;
  }
  v4 = 420.0;
  if ( v2 < v3 )
    v2 = v3;
  if ( (float)(v2 + -60.0) > 420.0 )
    v4 = v2 + -60.0;
  if ( v4 > 442.0 )
    v4 = 442.0;
  if ( v2 < v4 )
    return v2;
  return v4;
}

- (float)adaptiveBasePanelHeight {
  float v3; 
  float v4; 
  float *v5; 

  v3 = [self desiredPanelHeight];
  v4 = 30.0;
  v5 = &flt_6F54;
  if ( objc_msgSend(self->_appDrawerButtons, "count") == NULL )
    v5 = &flt_6F58;
  if ( self->_mediaIdleCompact == 0 )
    v4 = 0.0;
  return (float)(v3 - *v5) - v4;
}

- (float)settingsExpansionForBaseHeight:(float)a3 {
  if ( self->_expandedSettings == 0 )
    return 0.0f;
  CGRect bounds = [self screenBounds];
  float difference = bounds.size.height - 20.0f - a3;
  float result = 0.0f;
  if ( difference > 0.0f )
    result = difference;
  if ( result > 24.0f )
    result = 24.0f;
  return result;
}

- (void)updateAdaptivePanelHeightAnimated:(BOOL)animated {
  if (!_panel || !_bottomBar || !_mediaContainer)
    return;

  CGFloat baseHeight = [self adaptiveBasePanelHeight] + (_torchLevelRowShown ? flt_7150 : flt_7154);
  CGFloat height = baseHeight + [self settingsExpansionForBaseHeight:baseHeight];
  CGFloat oldHeight = _panelHeight;
  CGFloat delta = height - oldHeight;
  if (fabsf(delta) < 0.01f)
    return;

  CGFloat visible = [self visible];
  BOOL fullyOpen = _open && visible >= oldHeight - 1.0f;
  _panelHeight = height;
  void (^layout)(void) = ^{
    CGPoint center = _bottomBar.center;
    _bottomBar.center = CGPointMake(center.x, center.y + delta);
    center = _torchLevelRow.center;
    _torchLevelRow.center = CGPointMake(center.x, center.y + delta);
    _playerCenterY += delta * 0.5f;
    center = _mediaContainer.center;
    _mediaContainer.center = CGPointMake(center.x, center.y + delta * 0.5f);
    CGRect bounds = _panel.bounds;
    bounds.size.height = height + 10.0f;
    _panel.bounds = bounds;
    center = _panel.center;
    _panel.center = CGPointMake(center.x, [self screenBounds].size.height - height + bounds.size.height * 0.5f);
    _panel.layer.shadowPath = [UIBezierPath bezierPathWithRect:bounds].CGPath;
    _settingsBackdrop.frame = bounds;
    [self setVisible:fullyOpen ? height : fminf(height, fmaxf(0.0f, height * visible / fmaxf(oldHeight, 1.0f)))];
  };
  if (animated && _open && visible > 1.0f && !_localDragging && !_remoteDragging) {
    [UIView animateWithDuration:0.22 delay:0.0 options:UIViewAnimationOptionBeginFromCurrentState
      animations:layout completion:nil];
  } else {
    layout();
  }
  return;
}

- (id)switchButton:(id)a3 title:(id)a4 frame:(CGRect)a5 action:(SEL)a6 {
  int v6; 
  unsigned char v7; 
  id v8; 
  id v9; 
  id v10; 
  CFStringRef v11; 
  int v12; 
  Class Class; 
  bool v14; 
  id v15; 
  int v16; 
  UIColor *v17; 
  NSMutableArray *switchButtons; 
  NSMutableArray *v19; 
  UIButton *object; 

  v6 = 0;
  object = objc_msgSend([UIButton class], "buttonWithType:", 0);
  [(id)object setFrame:CGRectMake(a5.origin.x, a5.origin.y, a5.size.width, a5.size.height)];
  v7 = (unsigned char)objc_msgSend(a4, "isEqualToString:", @"flashlight");
  v8 = objc_msgSend(a4, "isEqualToString:", @"voicerecording");
  v9 = objc_msgSend(a3, "isEqualToString:", @"com.controlsix.ssh");
  v10 = objc_msgSend(a3, "isEqualToString:", @"com.controlsix.telegacy-notifications");
  if ( v8 == NULL )
  {
    if ( v10 != NULL )
    {
      v11 = sub_C80C();
      v6 = (int)sub_1E6B6(v11);
    }
    else if ( v9 != NULL )
    {
      v6 = sub_15844("status") == 0;
    }
    else
    {
      v12 = v7;
      if ( v7 != 0 )
        v12 = 1;
      v6 = (a3 == NULL) | v12;
    }
  }
  Class = objc_getClass("FSSwitchPanel");
  if ( a3 != NULL && Class != NULL )
  {
    v14 = v9 == NULL;
    if ( v9 == NULL )
      v14 = v10 == NULL;
    if ( v14 )
    {
      v15 = objc_msgSend(Class, "sharedPanel");
      v6 = objc_msgSend(v15, "stateForSwitchIdentifier:", a3) == 1;
    }
  }
  v16 = sub_79E8(a4, v6, 24.0f);
  objc_msgSend(object, "setImage:forState:", v16, 0);
  v17 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(object, "setBackgroundColor:", v17);
  objc_msgSend(object, "setAdjustsImageWhenHighlighted:", 1);
  objc_msgSend(object, "setShowsTouchWhenHighlighted:", 1);
  if ( a3 != NULL )
  {
    objc_setAssociatedObject(object, &byte_2BED8, a3, 1);
    objc_setAssociatedObject(object, &byte_2BED9, a4, 1);
    switchButtons = self->_switchButtons;
    if ( switchButtons == NULL )
    {
      v19 = objc_msgSend([NSMutableArray class], "alloc");
      switchButtons = objc_msgSend(v19, "init");
      self->_switchButtons = switchButtons;
    }
    objc_msgSend(switchButtons, "addObject:", object);
  }
  objc_msgSend(object, "addTarget:action:forControlEvents:", self, a6, 64);
  return object;
}

- (id)sliderWithFrame:(CGRect)a3 action:(SEL)a4 {
  CGFloat x; 
  CGFloat y; 
  UISlider *v6; 
  UISlider *v7; 
  UISlider *v8; 
  UIScreen *v9; 
  CFStringRef v10; 
  NSString *v11; 
  id v12; 
  UIImage *v13; 
  CGImageRef v14; 
  id v15; 
  NSString *v16; 
  id v17; 
  UIImage *v18; 
  id v19; 
  id v20; 
  id v21; 
  id v22; 
  UIImage *v23; 
  UIImage *v24; 
  id v26; 
  id v27; 
  UISlider *v28; 

  x = a3.origin.x;
  y = a3.origin.y;
  v6 = objc_msgSend([UISlider class], "alloc");
  v7 = [(id)v6 initWithFrame:CGRectMake(x, y, a3.size.width, a3.size.height)];
  v8 = objc_msgSend(v7, "autorelease");
  [(id)v8 setMinimumValue:0.0f];
  v28 = v8;
  [(id)v8 setMaximumValue:1.0f];
  v26 = sub_9160(@"SwitcherSliderTrackMin");
  v27 = sub_9160(@"SwitcherSliderTrackMax");
  v9 = objc_msgSend([UIScreen class], "mainScreen");
  v10 = @"";
  if ( [(UIImage *)v9 scale] >= 2.0 )
    v10 = @"@2x";
  v11 = objc_msgSend([NSString class], "stringWithFormat:", @"%@%@.png", @"slider-thumb", v10);
  v12 = objc_msgSend(@"/Library/ControlSix/Icons", "stringByAppendingPathComponent:", v11);
  v13 = objc_msgSend([UIImage class], "imageWithContentsOfFile:", v12);
  if ( v13 != NULL )
  {
LABEL_4:
    if ( objc_msgSend(v10, "length") == NULL )
      goto LABEL_12;
    if ( [(UIImage *)v13 scale] >= 1.5 )
      goto LABEL_12;
    v14 = objc_msgSend(v13, "CGImage");
    v15 = objc_msgSend(v13, "imageOrientation");
    v13 = [(id)[UIImage class] imageWithCGImage:v14 scale:2.0f orientation:v15];
    if ( v13 != NULL )
      goto LABEL_12;
    goto LABEL_11;
  }
  if ( objc_msgSend(v10, "length") != NULL )
  {
    v16 = objc_msgSend([NSString class], "stringWithFormat:", @"%@.png", @"slider-thumb");
    v17 = objc_msgSend(@"/Library/ControlSix/Icons", "stringByAppendingPathComponent:", v16);
    v18 = objc_msgSend([UIImage class], "imageWithContentsOfFile:", v17);
    if ( v18 != NULL )
    {
      v13 = v18;
      goto LABEL_4;
    }
  }
LABEL_11:
  v13 = (UIImage *)sub_9160(@"SwitcherSliderThumb");
LABEL_12:
  if ( v26 != NULL )
    v19 = objc_msgSend(v26, "stretchableImageWithLeftCapWidth:topCapHeight:", 10, 0);
  else
    v19 = sub_9224(1);
  v20 = v19;
  if ( v27 != NULL )
    v21 = objc_msgSend(v27, "stretchableImageWithLeftCapWidth:topCapHeight:", 6, 0);
  else
    v21 = sub_9224(0);
  v22 = v21;
  objc_msgSend(v28, "setMinimumTrackImage:forState:", v20, 0);
  objc_msgSend(v28, "setMaximumTrackImage:forState:", v22, 0);
  if ( v13 != NULL )
  {
    objc_msgSend(v28, "setThumbImage:forState:", v13, 0);
    objc_msgSend(v28, "setThumbImage:forState:", v13, 1);
  }
  else
  {
    v23 = sub_9470(0);
    objc_msgSend(v28, "setThumbImage:forState:", v23, 0);
    v24 = sub_9470(1);
    objc_msgSend(v28, "setThumbImage:forState:", v24, 1);
  }
  objc_msgSend(v28, "addTarget:action:forControlEvents:", self, a4, 4096);
  return v28;
}

- (id)sliderRowNamed:(id)a3 frame:(CGRect)a4 fallback:(SEL)a5 {
  CGFloat x; 
  UIView *v7; 
  UIView *v8; 
  UIColor *v9; 
  id v10; 
  SEL v11; 
  UIButton *v12; 
  UIBezierPath *v13; 
  UIColor *v14; 
  UIImage *ImageFromCurrentImageContext; 
  UIImageView *v16; 
  int v17; 
  CFStringRef v18; 
  float v19; 
  id v20; 
  UIButton *v21; 
  CFStringRef v22; 
  UIImage *v23; 
  UIImageView *v24; 
  UIView *v26; 
  SEL v28; 

  x = a4.origin.x;
  v7 = objc_msgSend([UIView class], "alloc");
  v8 = [(id)v7 initWithFrame:CGRectMake(x, a4.origin.y, a4.size.width, a4.size.height)];
  v26 = objc_msgSend(v8, "autorelease");
  v9 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v26, "setBackgroundColor:", v9);
  objc_msgSend(v26, "setOpaque:", 0);
  v10 = objc_msgSend(a3, "isEqualToString:", @"Brightness");
  v11 = sel_registerName("brightnessStep:");
  if ( v10 == NULL )
    v11 = sel_registerName("volumeStep:");
  v28 = v11;
  v12 = objc_msgSend([UIButton class], "buttonWithType:", 0);
  [(id)v12 setFrame:CGRectMake(0.0f, 0.0f, 40.0f, a4.size.height)];
  UIGraphicsBeginImageContextWithOptions(CGSizeMake(20.0f, 14.0f), false, 0.0);
  v13 = objc_msgSend([UIBezierPath class], "bezierPath");
  [(id)v13 moveToPoint:CGPointMake(2.0f, 3.0f)];
  [(id)v13 addLineToPoint:CGPointMake(9.0f, 9.0f)];
  [(id)v13 addLineToPoint:CGPointMake(16.0f, 3.0f)];
  [(id)v13 setLineWidth:2.0f];
  objc_msgSend(v13, "setLineCapStyle:", 1);
  objc_msgSend(v13, "setLineJoinStyle:", 1);
  v14 = objc_msgSend([UIColor class], "whiteColor");
  objc_msgSend(v14, "setStroke");
  objc_msgSend(v13, "stroke");
  ImageFromCurrentImageContext = UIGraphicsGetImageFromCurrentImageContext();
  UIGraphicsEndImageContext();
  objc_msgSend(v12, "setImage:forState:", ImageFromCurrentImageContext, 0);
  v16 = objc_msgSend(v12, "imageView");
  objc_msgSend(v16, "setContentMode:", 4);
  [(id)v12 setAlpha:0.69999999f];
  v17 = 1;
  if ( v10 == NULL )
    v17 = 2;
  objc_msgSend(v12, "setTag:", v17);
  v18 = @"Brightness options";
  if ( v10 == NULL )
    v18 = @"Volume options";
  objc_msgSend(v12, "setAccessibilityLabel:", v18);
  objc_msgSend(v12, "setAccessibilityValue:", @"Collapsed");
  objc_msgSend(v12, "setAdjustsImageWhenHighlighted:", 0);
  objc_msgSend(v12, "setShowsTouchWhenHighlighted:", 1);
  objc_msgSend(v12, "addTarget:action:forControlEvents:", self, @selector(expandedSettingsPressed:), 64);
  objc_msgSend(v26, "addSubview:", v12);
  v19 = floorf((float)(a4.size.height + -24.0) * 0.5);
  v20 = [(id)self sliderWithFrame:CGRectMake(42.0f, v19, (float)(a4.size.width + -84.0), 24.0f) action:a5];
  objc_msgSend(v26, "addSubview:", v20);
  v21 = objc_msgSend([UIButton class], "buttonWithType:", 0);
  [(id)v21 setFrame:CGRectMake((float)(a4.size.width + -40.0), 0.0f, 40.0f, a4.size.height)];
  v22 = @"sun";
  if ( v10 == NULL )
    v22 = @"speaker";
  v23 = sub_79E8(v22, 1, 20.0f);
  objc_msgSend(v21, "setImage:forState:", v23, 0);
  v24 = objc_msgSend(v21, "imageView");
  objc_msgSend(v24, "setContentMode:", 4);
  [(id)v21 setAlpha:1.0f];
  objc_msgSend(v21, "setTag:", 1);
  objc_msgSend(v21, "setAdjustsImageWhenHighlighted:", 0);
  objc_msgSend(v21, "setShowsTouchWhenHighlighted:", 1);
  objc_msgSend(v21, "addTarget:action:forControlEvents:", self, v28, 64);
  objc_msgSend(v26, "addSubview:", v21);
  return v26;
}

- (id)positionRowWithFrame:(CGRect)a3 {
  CGFloat y; 
  CGFloat x; 
  UIView *v6; 
  UIView *v7; 
  UIView *v8; 
  UIColor *v9; 
  UILabel *v10; 
  UILabel *v11; 
  UILabel *v12; 
  UILabel *v13; 
  UILabel *v14; 
  char v15; 
  UILabel *elapsedLabel; 
  UIColor *v17; 
  UIColor *v18; 
  UIColor *v19; 
  UIFont *v20; 
  int v21; 
  int v22; 
  bool v23; 
  CSController *v24; 
  id v25; 
  UISlider *v26; 
  UIView *v29; 

  y = a3.origin.y;
  x = a3.origin.x;
  v6 = objc_msgSend([UIView class], "alloc");
  v7 = [(id)v6 initWithFrame:CGRectMake(x, y, a3.size.width, a3.size.height)];
  v8 = objc_msgSend(v7, "autorelease");
  v9 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v8, "setBackgroundColor:", v9);
  v29 = v8;
  objc_msgSend(v8, "setOpaque:", 0);
  v10 = objc_msgSend([UILabel class], "alloc");
  v11 = [(id)v10 initWithFrame:CGRectMake(2.0f, 5.0f, 38.0f, 24.0f)];
  self->_elapsedLabel = objc_msgSend(v11, "autorelease");
  v12 = objc_msgSend([UILabel class], "alloc");
  v13 = [(id)v12 initWithFrame:CGRectMake((float)(a3.size.width + -40.0), 5.0f, 38.0f, 24.0f)];
  v14 = objc_msgSend(v13, "autorelease");
  v15 = 1;
  self->_remainingLabel = v14;
  elapsedLabel = self->_elapsedLabel;
  do
  {
    v17 = objc_msgSend([UIColor class], "clearColor");
    objc_msgSend(elapsedLabel, "setBackgroundColor:", v17);
    v18 = [(id)[UIColor class] colorWithWhite:1.0f alpha:0.88f];
    objc_msgSend(elapsedLabel, "setTextColor:", v18);
    v19 = objc_msgSend([UIColor class], "blackColor");
    objc_msgSend(elapsedLabel, "setShadowColor:", v19);
    [(id)elapsedLabel setShadowOffset:CGSizeMake(0.0f, -1.0f)];
    v20 = [(id)[UIFont class] boldSystemFontOfSize:11.0f];
    objc_msgSend(elapsedLabel, "setFont:", v20);
    v21 = 2;
    v22 = v15 & 1;
    if ( v22 != 0 )
      v21 = 0;
    objc_msgSend(elapsedLabel, "setTextAlignment:", v21);
    objc_msgSend(v29, "addSubview:", elapsedLabel);
    v23 = v22 == 0;
    v15 = 0;
    elapsedLabel = v14;
  }
  while ( !v23 );
  v24 = self;
  v25 = [(id)self sliderWithFrame:CGRectMake(42.0f, 2.0f, (float)(a3.size.width + -84.0), 30.0f) action:@selector(positionChanged:)];
  v26 = (UISlider *)objc_msgSend(v25, "retain");
  self->_positionSlider = v26;
  objc_msgSend(v26, "addTarget:action:forControlEvents:", self, @selector(positionTrackingBegan:), 1);
  objc_msgSend(v24->_positionSlider, "addTarget:action:forControlEvents:", v24, @selector(positionTrackingEnded:), 192);
  objc_msgSend(v24->_positionSlider, "addTarget:action:forControlEvents:", v24, @selector(positionTrackingCancelled:), 256);
  objc_msgSend(v29, "addSubview:", self->_positionSlider);
  [(id)v29 setAlpha:0.0f];
  objc_msgSend(v29, "setHidden:", 1);
  return v29;
}

- (id)mediaButtonNamed:(id)a3 frame:(CGRect)a4 tag:(int)a5 {
  CGFloat x; 
  UIButton *v7; 
  UIColor *v8; 
  UIImage *v9; 
  UIImage *v10; 
  UIImage *v11; 
  UIImage *v12; 
  UIImage *v13; 
  UIImage *v14; 
  UIColor *v15; 
  UIImage *v16; 

  x = a4.origin.x;
  v7 = objc_msgSend([UIButton class], "buttonWithType:", 0);
  [(id)v7 setFrame:CGRectMake(x, a4.origin.y, a4.size.width, a4.size.height)];
  objc_msgSend(v7, "setTag:", a5);
  v8 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v7, "setBackgroundColor:", v8);
  v9 = sub_A1A4(a3, @"");
  v10 = sub_A1A4(a3, @"_p");
  v11 = sub_A1A4(a3, @"_d");
  if ( v9 != NULL )
  {
    v12 = v11;
    objc_msgSend(v7, "setImage:forState:", v9, 0);
    if ( v10 == NULL )
      v10 = v9;
    objc_msgSend(v7, "setImage:forState:", v10, 1);
    if ( v12 == NULL )
      v12 = v9;
    objc_msgSend(v7, "setImage:forState:", v12, 2);
  }
  else
  {
    v13 = sub_A510(0);
    objc_msgSend(v7, "setBackgroundImage:forState:", v13, 0);
    v14 = sub_A510(1);
    objc_msgSend(v7, "setBackgroundImage:forState:", v14, 1);
    objc_msgSend(a3, "isEqualToString:", @"play");
    v15 = [(id)[UIColor class] colorWithWhite:0.02f alpha:1.0f];
    v16 = sub_A854((int)a3, v15);
    objc_msgSend(v7, "setImage:forState:", v16, 0);
  }
  objc_msgSend(v7, "setAdjustsImageWhenHighlighted:", 0);
  objc_msgSend(v7, "setAdjustsImageWhenDisabled:", 0);
  objc_msgSend(v7, "addTarget:action:forControlEvents:", self, @selector(mediaPressed:), 64);
  return v7;
}

- (void)buildContents {
  CSPanelView *panel; 
  float width; 
  float panelHeight; 
  float *v14; 
  float v15; 
  float *v16; 
  float v17; 
  float v18; 
  float *v19; 
  float v20; 
  float *v21; 
  float v22; 
  float v23; 
  float v24; 
  float v25; 
  float v26; 
  float v27; 
  float v28; 
  float *v29; 
  float v30; 
  float *v31; 
  float v32; 
  NSArray *v33; 
  NSArray *v34; 
  NSArray *v35; 
  NSArray *v36; 
  NSArray *v37; 
  NSArray *v38; 
  id v39; 
  NSArray *v40; 
  NSArray *v41; 
  id v42; 
  NSArray *v43; 
  float *v44; 
  float v45; 
  NSArray *v46; 
  float v47; 
  NSArray *v48; 
  NSArray *v49; 
  id v50; 
  id v51; 
  void *i; 
  id v53; 
  id v54; 
  id v55; 
  id v56; 
  UIView *v57; 
  UIView *v58; 
  CSController *v59; 
  UIColor *v60; 
  CSInsetView *v61; 
  CSInsetView *v62; 
  UIColor *v63; 
  float v64; 
  float *v65; 
  float v66; 
  float v67; 
  float v68; 
  CSToggleScrollView *v69; 
  const char *topBar; 
  CSToggleScrollView *v71; 
  float v72; 
  CGPoint origin; 
  CGSize size; 
  CSToggleScrollView *v75; 
  CSController *v76; 
  UIColor *v77; 
  void *v78; 
  id v79; 
  float v80; 
  unsigned int v81; 
  NSNull *v82; 
  NSNull *v83; 
  id v84; 
  int v85; 
  const char *v86; 
  id v87; 
  id v88; 
  id v89; 
  UIButton *v90; 
  id v91; 
  id v92; 
  UILongPressGestureRecognizer *v93; 
  UILongPressGestureRecognizer *v94; 
  UILongPressGestureRecognizer *v95; 
  UIView *v96; 
  NSArray *v97; 
  id v98; 
  UISlider *v99; 
  UIView *v100; 
  UIView *v101; 
  UIColor *v102; 
  UIView *v103; 
  const char *mediaContainer; 
  UIView *v105; 
  float v106; 
  UIView *v107; 
  UIColor *v108; 
  float v109; 
  UIButton *v110; 
  float *v111; 
  float v112; 
  UIButton *shuffleButton; 
  UIImage *v114; 
  CSController *v115; 
  UIButton *v116; 
  const char *mediaBar; 
  UIButton *mediaAppButton; 
  UIImage *v119; 
  UIImageView *v120; 
  float v121; 
  id v122; 
  NSArray *v123; 
  const char *v124; 
  NSArray *v125; 
  float v126; 
  float v127; 
  float v128; 
  float v129; 
  unsigned int j; 
  id v131; 
  UIButton *v132; 
  const char *v134; 
  CGFloat MaxY; 
  const char *mediaPlayButton; 
  float v137; 
  float v138; 
  float v139; 
  float *v140; 
  float *v141; 
  float v142; 
  int v143; 
  UILabel *v144; 
  const char *v145; 
  UILabel *v146; 
  float v147; 
  float v148; 
  UILabel *v149; 
  UIColor *v150; 
  UIColor *v151; 
  UIColor *v152; 
  float v153; 
  UIFont *v154; 
  CFStringRef v155; 
  id v156; 
  NSString *v157; 
  const char *v158; 
  float v159; 
  UIView *v160; 
  UIView *v161; 
  NSArray *v162; 
  id v163; 
  UISlider *v164; 
  CSPanelView *v165; 
  UIView *volumeRow; 
  unsigned int v167; 
  NSArray *v168; 
  UIView *v169; 
  UIView *v170; 
  UIView *v171; 
  UIColor *v172; 
  float v173; 
  float *v174; 
  float v175; 
  float v176; 
  id v177; 
  SEL v178; 
  CFStringRef v179; 
  NSArray *v180; 
  id v181; 
  id v182; 
  UIView *v183; 
  UIView *v184; 
  UIColor *v185; 
  UILabel *v186; 
  UILabel *v187; 
  UILabel *v188; 
  UIFont *v189; 
  UIColor *v190; 
  UIColor *v191; 
  const char *torchLevelRow; 
  UISlider *v193; 
  UILabel *v194; 
  const char *v195; 
  UILabel *v196; 
  UILabel *v197; 
  UIFont *v198; 
  UIColor *v199; 
  UIColor *v200; 
  float v201; 
  float v202; 
  float v203; 
  float v204; 
  float v205; 
  NSNull *v206; 
  CSController *v207; 
  SEL v208; 
  NSArray *v209; 
  NSNull *v210; 
  NSArray *v211; 
  NSArray *v212; 
  float v213; 
  id v214; 
  id v215; 
  id v216; 
  id v217; 
  id v218; 
  float v219; 
  long long v220; 
  long long v221; 
  long long v222; 
  long long v223; 
  CGRect v224; 
  uint8_t v225[64]; 
  uint32_t v226[13]; 
  CGRect rect; 
  CGRect v236; 

  panel = self->_panel;
  if ( panel != NULL )
  {
    objc_msgSend_stret(&v224, panel, "bounds");
    width = v224.size.width;
  }
  else
  {
    width = 0.0;
  }
  panelHeight = self->_panelHeight;
  v14 = &flt_A938;
  if ( panelHeight < 350.0 )
    v14 = &flt_A93C;
  v15 = *v14;
  v16 = &flt_A944;
  v17 = v15 * 0.5;
  if ( panelHeight < 350.0 )
    v16 = &flt_A948;
  v18 = *v16;
  v19 = &flt_A94C;
  if ( panelHeight < 350.0 )
    v19 = &flt_A950;
  v20 = *v19;
  v21 = &flt_A954;
  if ( panelHeight < 350.0 )
    v21 = &flt_A958;
  v22 = *v21;
  v23 = 8.0;
  v24 = v20 + (float)((float)((float)(v17 + v18) - v20) * 1.3f);
  v25 = 14.0;
  if ( panelHeight < 350.0 )
    v25 = 8.0;
  v26 = v24 - v17;
  v27 = (float)(v24 - v17) + (float)((float)(v15 + 5.0) * 1.3f);
  v202 = (float)(panelHeight - v22) - v25;
  v28 = floorf((float)((float)(v27 + v15) + v202) * 0.5);
  v29 = &flt_A95C;
  if ( panelHeight < 350.0 )
    v29 = &flt_A960;
  v30 = *v29;
  v31 = &flt_A964;
  if ( panelHeight < 350.0 )
    v31 = &flt_A968;
  v203 = *v31;
  v32 = (float)((float)(v30 + 2.0) + *v31) + 8.0;
  v201 = floorf(v28 - (float)(v32 * 0.5));
  self->_playerCenterY = v28;
  v207 = self;
  v33 = objc_msgSend([NSArray class], "arrayWithObjects:", @"com.a3tweaks.switch.rotation-lock", @"com.a3tweaks.switch.rotation", 0);
  v34 = objc_msgSend([NSArray class], "arrayWithObjects:", @"rotation", 0);
  v217 = sub_C49C(v33, v34);
  v35 = objc_msgSend([NSArray class], "arrayWithObjects:", @"com.a3tweaks.switch.do-not-disturb", @"com.a3tweaks.switch.dnd", 0);
  v36 = objc_msgSend([NSArray class], "arrayWithObjects:", @"disturb", @"dnd", 0);
  v215 = sub_C49C(v35, v36);
  v37 = objc_msgSend([NSArray class], "arrayWithObjects:", @"com.a3tweaks.switch.cellular-data", @"com.a3tweaks.switch.cellular", 0);
  v38 = objc_msgSend([NSArray class], "arrayWithObjects:", @"cellular-data", @"cellular", 0);
  v39 = sub_C49C(v37, v38);
  v40 = objc_msgSend([NSArray class], "arrayWithObjects:", @"com.controlsix.ssh", @"com.ichitaso.sshflipswitch", @"com.jamied360.switch.ssh", @"com.a3tweaks.switch.ssh", @"com.a3tweaks.switch.openssh", 0);
  v41 = objc_msgSend([NSArray class], "arrayWithObjects:", @"openssh", @"ssh", 0);
  v42 = sub_C49C(v40, v41);
  v206 = objc_msgSend([NSNull class], "null");
  v43 = objc_msgSend([NSArray class], "arrayWithObjects:", @"com.a3tweaks.switch.wifi", @"com.a3tweaks.switch.bluetooth", v206, v217, v206, v206, @"com.a3tweaks.switch.airplane-mode", v206, @"com.a3tweaks.switch.location", v215, v39, v42, 0);
  v44 = &flt_A96C;
  if ( panelHeight < 350.0 )
    v44 = &flt_A970;
  v45 = *v44;
  v46 = objc_msgSend([NSArray class], "arrayWithObjects:", @"wifi", @"bluetooth", @"closeapps", @"rotation", @"screenrecording", @"voicerecording", @"airplane", @"respring", @"location", @"night", @"cellular", @"ssh", 0);
  v47 = 7.0;
  if ( panelHeight < 350.0 )
    v23 = 7.0;
  v48 = objc_msgSend([NSArray class], "arrayWithObjects:", @"prefs:root=WIFI", @"prefs:root=Bluetooth", @"", @"prefs:root=General", @"", @"", @"prefs:root=AIRPLANE_MODE", @"", @"prefs:root=Privacy&path=LOCATION", @"prefs:root=NOTIFICATIONS_ID", @"prefs:root=General&path=Network", @"", 0);
  v204 = v22;
  if ( sub_C80C() != NULL )
  {
    v212 = objc_msgSend(v43, "arrayByAddingObject:", @"com.controlsix.telegacy-notifications");
    v211 = objc_msgSend(v46, "arrayByAddingObject:", @"telegacynotifications");
    v209 = objc_msgSend(v48, "arrayByAddingObject:", @"");
    v226[0] = objc_msgSend([NSNumber class], "numberWithInt:", 0);
    v226[1] = objc_msgSend([NSNumber class], "numberWithInt:", 1);
    v226[2] = objc_msgSend([NSNumber class], "numberWithInt:", 2);
    v226[3] = objc_msgSend([NSNumber class], "numberWithInt:", 12);
    v226[4] = objc_msgSend([NSNumber class], "numberWithInt:", 4);
    v226[5] = objc_msgSend([NSNumber class], "numberWithInt:", 5);
    v226[6] = objc_msgSend([NSNumber class], "numberWithInt:", 3);
    v226[7] = objc_msgSend([NSNumber class], "numberWithInt:", 6);
    v226[8] = objc_msgSend([NSNumber class], "numberWithInt:", 7);
    v226[9] = objc_msgSend([NSNumber class], "numberWithInt:", 8);
    v226[10] = objc_msgSend([NSNumber class], "numberWithInt:", 9);
    v226[11] = objc_msgSend([NSNumber class], "numberWithInt:", 10);
    v226[12] = objc_msgSend([NSNumber class], "numberWithInt:", 11);
    v49 = objc_msgSend([NSArray class], "arrayWithObjects:count:", v226, 13);
    v218 = objc_msgSend([NSMutableArray class], "array");
    v216 = objc_msgSend([NSMutableArray class], "array");
    v214 = objc_msgSend([NSMutableArray class], "array");
    v220 = 0;
    v221 = 0;
    v222 = 0;
    v223 = 0;
    v50 = objc_msgSend(v49, "countByEnumeratingWithState:objects:count:", &v220, v225, 16);
    if ( v50 != NULL )
    {
      v51 = v50;
      v208 = *(SEL *)v221;
      do
      {
        for ( i = NULL; i != v51; i = (char *)i + 1 )
        {
          if ( *(SEL *)v221 != v208 )
            objc_enumerationMutation(v49);
          v53 = objc_msgSend(*(id *)(cs_hidword(v220) + 4 * (uint32_t)i), "unsignedIntegerValue");
          v54 = objc_msgSend(v212, "objectAtIndex:", v53);
          objc_msgSend(v218, "addObject:", v54);
          v55 = objc_msgSend(v211, "objectAtIndex:", v53);
          objc_msgSend(v216, "addObject:", v55);
          v56 = objc_msgSend(v209, "objectAtIndex:", v53);
          objc_msgSend(v214, "addObject:", v56);
        }
        v51 = objc_msgSend(v49, "countByEnumeratingWithState:objects:count:", &v220, v225, 16);
      }
      while ( v51 != NULL );
    }
  }
  else
  {
    v214 = v48;
    v216 = v46;
    v218 = v43;
  }
  v57 = objc_msgSend([UIView class], "alloc");
  v58 = [(id)v57 initWithFrame:CGRectMake(7.0f, v23, (float)(width + -14.0), v45)];
  v59 = v207;
  v207->_topBar = objc_msgSend(v58, "autorelease");
  v60 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v207->_topBar, "setBackgroundColor:", v60);
  objc_msgSend(v207->_topBar, "setOpaque:", 0);
  objc_msgSend(v207->_topBar, "setClipsToBounds:", 1);
  objc_msgSend(v59->_panel, "addSubview:", v59->_topBar);
  v61 = objc_msgSend([CSInsetView class], "alloc");
  v62 = [(id)v61 initWithFrame:CGRectMake(0.0f, 2.0f, (float)(width + -14.0), (float)(v45 + -4.0))];
  v207->_topBacking = objc_msgSend(v62, "autorelease");
  v63 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v207->_topBacking, "setBackgroundColor:", v63);
  objc_msgSend(v207->_topBacking, "setOpaque:", 0);
  objc_msgSend(v207->_topBacking, "setUserInteractionEnabled:", 0);
  objc_msgSend(v207->_topBacking, "setContentMode:", 3);
  objc_msgSend(v59->_topBar, "addSubview:", v59->_topBacking);
  v64 = v45;
  v65 = &flt_A974;
  v66 = 6.0;
  if ( panelHeight < 350.0 )
    v65 = &flt_A978;
  v67 = *v65;
  v68 = 6.0;
  v213 = v64;
  if ( panelHeight < 350.0 )
    v68 = 5.0;
  v69 = objc_msgSend([CSToggleScrollView class], "alloc");
  topBar = (const char *)v207->_topBar;
  v71 = v69;
  v72 = (float)((float)((float)(width + -14.0) - (float)(v68 + v68)) - v67) * 0.25;
  if ( topBar != NULL )
  {
    objc_msgSend_stret(&v224, topBar, "bounds");
    origin = v224.origin;
    size = v224.size;
  }
  else
  {
    origin = CGPointZero;
    memset(&v224, 0, sizeof(v224));
    size = CGSizeZero;
  }
  v75 = [(id)v71 initWithFrame:(CGRect){origin, size}];
  v76 = v207;
  v207->_topScroll = (UIScrollView *)objc_msgSend(v75, "autorelease");
  v77 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v207->_topScroll, "setBackgroundColor:", v77);
  objc_msgSend(v207->_topScroll, "setOpaque:", 0);
  objc_msgSend(v207->_topScroll, "setClipsToBounds:", 1);
  objc_msgSend(v207->_topScroll, "setShowsHorizontalScrollIndicator:", 0);
  objc_msgSend(v207->_topScroll, "setShowsVerticalScrollIndicator:", 0);
  objc_msgSend(v207->_topScroll, "setDirectionalLockEnabled:", 1);
  objc_msgSend(v207->_topScroll, "setDelaysContentTouches:", 0);
  objc_msgSend(v207->_topScroll, "setCanCancelContentTouches:", 1);
  objc_msgSend(v207->_topScroll, "setScrollEnabled:", 1);
  objc_msgSend(v207->_topScroll, "setAlwaysBounceHorizontal:", 1);
  objc_msgSend(v207->_topScroll, "setAlwaysBounceVertical:", 0);
  v78 = v218;
  v79 = objc_msgSend(v218, "count");
  [(id)v207->_topScroll setContentSize:CGSizeMake((float)((float)((float)(v68 + v68) + v67) + (float)(v72 * (float)((unsigned int)v79 - 1))), v213)];
  objc_msgSend(v76->_topBar, "addSubview:", v76->_topScroll);
  if ( objc_msgSend(v218, "count") != NULL )
  {
    v80 = 5.5;
    if ( panelHeight < 350.0 )
      v80 = 5.0;
    v205 = floorf(v80);
    v81 = 0;
    do
    {
      v82 = (NSNull *)objc_msgSend(v78, "objectAtIndex:", v81);
      v83 = v82 == v206 ? nil : v82;
      v84 = objc_msgSend(v216, "objectAtIndex:", v81);
      if ( objc_msgSend(v84, "isEqualToString:", @"closeapps") != NULL )
      {
        v85 = 101;
        v86 = "utilityPressed:";
      }
      else
      {
        v87 = objc_msgSend(v84, "isEqualToString:", @"screenrecording");
        v86 = "screenRecordingPressed:";
        v85 = v81;
        if ( v87 == NULL )
        {
          v88 = objc_msgSend(v84, "isEqualToString:", @"voicerecording");
          v86 = "voiceRecordingPressed:";
          v85 = v81;
          if ( v88 == NULL )
          {
            v89 = objc_msgSend(v84, "isEqualToString:", @"respring");
            v85 = v81;
            v86 = "utilityPressed:";
            if ( v89 != NULL )
              v85 = 100;
            else
              v86 = "toggleSwitch:";
          }
        }
      }
      v210 = v83;
      v90 = [(id)v207 switchButton:v83 title:v84 frame:CGRectMake((float)(v68 + (float)((float)v81 * v72)), v205, v67, v67) action:sel_registerName(v86)];
      objc_msgSend(v90, "setTag:", v85);
      if ( objc_msgSend(v84, "isEqualToString:", @"closeapps") != NULL )
        v207->_closeAppsButton = v90;
      if ( objc_msgSend(v84, "isEqualToString:", @"screenrecording") != NULL )
        v207->_screenRecordingButton = v90;
      if ( objc_msgSend(v84, "isEqualToString:", @"voicerecording") != NULL )
      {
        v207->_voiceRecordingButton = v90;
        v207->_voiceRecordingCapsuleLayer = objc_msgSend([CALayer class], "layer");
        v91 = objc_msgSend(v90, "layer");
        objc_msgSend(v91, "addSublayer:", v207->_voiceRecordingCapsuleLayer);
      }
      v92 = objc_msgSend(v214, "objectAtIndex:", v81);
      if ( objc_msgSend(v92, "length") != NULL )
        objc_setAssociatedObject(v90, &word_2BEDA, v92, 1);
      if ( (objc_msgSend(v92, "length") != NULL || v210 != NULL)
        && objc_msgSend(v210, "isEqualToString:", @"com.controlsix.telegacy-notifications") == NULL )
      {
        v93 = objc_msgSend([UILongPressGestureRecognizer class], "alloc");
        v94 = objc_msgSend(v93, "initWithTarget:action:", v207, @selector(openSwitchSettings:));
        v95 = objc_msgSend(v94, "autorelease");
        [(id)v95 setMinimumPressDuration:0.55];
        [(id)v95 setAllowableMovement:12.0f];
        objc_msgSend(v95, "setCancelsTouchesInView:", 1);
        objc_msgSend(v90, "addGestureRecognizer:", v95);
      }
      v76 = v207;
      objc_msgSend(v207->_topScroll, "addSubview:", v90);
      v78 = v218;
      ++v81;
    }
    while ( v81 < (unsigned int)objc_msgSend(v218, "count") );
  }
  v96 = [(id)v76 sliderRowNamed:@"Brightness" frame:CGRectMake(8.0f, v26, (float)(width + -16.0), v15) fallback:@selector(brightnessChanged:)];
  v76->_brightnessRow = v96;
  v97 = objc_msgSend(v96, "subviews");
  v98 = objc_msgSend(v97, "objectAtIndex:", 1);
  v99 = (UISlider *)objc_msgSend(v98, "retain");
  v76->_brightness = v99;
  objc_msgSend(v99, "addTarget:action:forControlEvents:", v76, @selector(brightnessTrackingBegan:), 1);
  objc_msgSend(v76->_brightness, "addTarget:action:forControlEvents:", v76, @selector(brightnessTrackingEnded:), 448);
  objc_msgSend(v76->_panel, "addSubview:", v76->_brightnessRow);
  v100 = objc_msgSend([UIView class], "alloc");
  v101 = [(id)v100 initWithFrame:CGRectMake(7.0f, v201, (float)(width + -14.0), v32)];
  v76->_mediaContainer = objc_msgSend(v101, "autorelease");
  v102 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v76->_mediaContainer, "setBackgroundColor:", v102);
  objc_msgSend(v76->_mediaContainer, "setOpaque:", 0);
  objc_msgSend(v76->_mediaContainer, "setClipsToBounds:", 1);
  objc_msgSend(v76->_panel, "addSubview:", v76->_mediaContainer);
  v103 = objc_msgSend([UIView class], "alloc");
  mediaContainer = (const char *)v76->_mediaContainer;
  v105 = v103;
  if ( mediaContainer != NULL )
  {
    objc_msgSend_stret(&v224, mediaContainer, "bounds");
    v106 = v224.size.width + -6.0;
  }
  else
  {
    memset(&v224, 0, sizeof(v224));
    v106 = -6.0;
  }
  v107 = [(id)v105 initWithFrame:CGRectMake(3.0f, 4.0f, v106, v30)];
  v76->_mediaBar = objc_msgSend(v107, "autorelease");
  v108 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v76->_mediaBar, "setBackgroundColor:", v108);
  objc_msgSend(v76->_mediaBar, "setOpaque:", 0);
  objc_msgSend(v76->_mediaContainer, "addSubview:", v76->_mediaBar);
  v109 = 4.0;
  if ( panelHeight < 350.0 )
  {
    v109 = 3.0;
    v47 = 5.0;
  }
  v76->_mediaBarExpandedHeight = v30;
  v110 = objc_msgSend([UIButton class], "buttonWithType:", 0);
  v111 = &flt_C474;
  if ( panelHeight < 350.0 )
    v111 = &flt_C478;
  v112 = *v111;
  v76->_shuffleButton = v110;
  [(id)v110 setFrame:CGRectMake(v47, v109, v112, v112)];
  shuffleButton = v76->_shuffleButton;
  v114 = sub_C8A8(@"shuffle", 1, 24.0f);
  v115 = v76;
  objc_msgSend(shuffleButton, "setImage:forState:", v114, 0);
  objc_msgSend(v76->_shuffleButton, "setAdjustsImageWhenHighlighted:", 1);
  objc_msgSend(v76->_shuffleButton, "setShowsTouchWhenHighlighted:", 1);
  objc_msgSend(v115->_shuffleButton, "addTarget:action:forControlEvents:", v115, @selector(shufflePressed:), 64);
  objc_msgSend(v115->_mediaBar, "addSubview:", v115->_shuffleButton);
  v116 = objc_msgSend([UIButton class], "buttonWithType:", 0);
  mediaBar = (const char *)v76->_mediaBar;
  v76->_mediaAppButton = v116;
  if ( mediaBar != NULL )
  {
    objc_msgSend_stret(&v224, mediaBar, "bounds");
    [(id)v76->_mediaAppButton setFrame:CGRectMake((float)((float)(v224.size.width - v47) - v112), v109, v112, v112)];
  }
  else
  {
    memset(&v224, 0, sizeof(v224));
    [(id)v116 setFrame:CGRectMake((float)((float)(0.0 - v47) - v112), v109, v112, v112)];
  }
  mediaAppButton = v76->_mediaAppButton;
  v119 = sub_CA48();
  objc_msgSend(mediaAppButton, "setImage:forState:", v119, 0);
  v120 = objc_msgSend(v76->_mediaAppButton, "imageView");
  objc_msgSend(v120, "setContentMode:", 2);
  objc_msgSend(v76->_mediaAppButton, "setClipsToBounds:", 1);
  v121 = 11.0;
  if ( panelHeight < 350.0 )
    v121 = 9.0;
  v122 = objc_msgSend(v76->_mediaAppButton, "layer");
  [(id)v122 setCornerRadius:v121];
  objc_msgSend(v76->_mediaAppButton, "setAdjustsImageWhenHighlighted:", 1);
  objc_msgSend(v76->_mediaAppButton, "setShowsTouchWhenHighlighted:", 1);
  objc_msgSend(v76->_mediaAppButton, "addTarget:action:forControlEvents:", v76, @selector(openNowPlayingApplication:), 64);
  objc_msgSend(v76->_mediaBar, "addSubview:", v76->_mediaAppButton);
  v123 = objc_msgSend([NSArray class], "arrayWithObjects:", @"previous", @"play", @"next", 0);
  v124 = (const char *)v76->_mediaBar;
  v125 = v123;
  if ( v124 != NULL )
  {
    objc_msgSend_stret(&v224, v124, "bounds");
    v126 = 0.5;
    v127 = (float)(v224.size.width + -157.0) * 0.5;
  }
  else
  {
    v127 = -78.5;
    v126 = 0.5;
  }
  v128 = floorf(v109 + (float)((float)(v112 + -47.0) * v126)) + 2.0;
  v129 = floorf(v127);
  for ( j = 0; j != 3; ++j )
  {
    v131 = objc_msgSend(v125, "objectAtIndex:", j);
    v132 = [(id)v207 mediaButtonNamed:v131 frame:CGRectMake((float)(v129 + (float)((float)j * 55.0)), v128, 47.0f, 47.0f) tag:j];
    objc_msgSend(v207->_mediaBar, "addSubview:", v132);
    if ( j == 1 )
      v207->_mediaPlayButton = v132;
  }
  v134 = (const char *)v207->_mediaAppButton;
  if ( v134 != NULL )
  {
    objc_msgSend_stret(&v224, v134, "frame");
    rect = v224;
  }
  else
  {
    rect.size.height = 0.0;
    rect.size.width = 0.0;
    rect.origin.y = 0.0;
    memset(&v224, 0, sizeof(v224));
    rect.origin.x = 0.0;
  }
  MaxY = CGRectGetMaxY(rect);
  mediaPlayButton = (const char *)v207->_mediaPlayButton;
  v137 = MaxY;
  if ( mediaPlayButton != NULL )
  {
    objc_msgSend_stret(&v224, mediaPlayButton, "frame");
    v236 = v224;
  }
  else
  {
    v236.size.height = 0.0;
    v236.size.width = 0.0;
    v236.origin.y = 0.0;
    memset(&v224, 0, sizeof(v224));
    v236.origin.x = 0.0;
  }
  v138 = CGRectGetMaxY(v236);
  if ( v137 < v138 )
    v137 = v138;
  v139 = ceilf(v137 + 3.0);
  v140 = &flt_C47C;
  if ( panelHeight < 350.0 )
    v140 = &flt_C480;
  v141 = &flt_C484;
  if ( panelHeight < 350.0 )
    v141 = &flt_C488;
  v207->_mediaBarCollapsedHeight = v139;
  v142 = *v140;
  v143 = *(uint32_t *)v141;
  v144 = objc_msgSend([UILabel class], "alloc");
  v145 = (const char *)v207->_mediaBar;
  v146 = v144;
  if ( v145 != NULL )
  {
    objc_msgSend_stret(&v224, v145, "bounds");
    v147 = v224.size.width;
  }
  else
  {
    v147 = 0.0;
    memset(&v224, 0, sizeof(v224));
  }
  v148 = 17.0;
  if ( panelHeight < 350.0 )
    v148 = 15.0;
  v149 = [(id)v146 initWithFrame:CGRectMake(v142, v143, (float)(v147 - (float)(v142 + v142)), v148)];
  v207->_mediaTitleLabel = objc_msgSend(v149, "autorelease");
  v150 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v207->_mediaTitleLabel, "setBackgroundColor:", v150);
  v151 = [(id)[UIColor class] colorWithWhite:1.0f alpha:0.95999998f];
  objc_msgSend(v207->_mediaTitleLabel, "setTextColor:", v151);
  v152 = objc_msgSend([UIColor class], "blackColor");
  objc_msgSend(v207->_mediaTitleLabel, "setShadowColor:", v152);
  [(id)v207->_mediaTitleLabel setShadowOffset:CGSizeMake(0.0f, -1.0f)];
  v153 = 13.0;
  if ( panelHeight < 350.0 )
    v153 = 12.0;
  v154 = [(id)[UIFont class] boldSystemFontOfSize:v153];
  objc_msgSend(v207->_mediaTitleLabel, "setFont:", v154);
  objc_msgSend(v207->_mediaTitleLabel, "setTextAlignment:", 1);
  objc_msgSend(v207->_mediaTitleLabel, "setLineBreakMode:", 4);
  v155 = sub_CB94();
  objc_msgSend(v207->_mediaTitleLabel, "setText:", v155);
  objc_msgSend(v207->_mediaBar, "addSubview:", v207->_mediaTitleLabel);
  objc_msgSend(v207->_mediaAppBundleID, "release");
  v156 = sub_CF98();
  v157 = (NSString *)objc_msgSend(v156, "copy");
  v158 = (const char *)v207->_mediaContainer;
  v207->_mediaAppBundleID = v157;
  if ( v158 != NULL )
  {
    objc_msgSend_stret(&v224, v158, "bounds");
    v159 = v224.size.width + -2.0;
  }
  else
  {
    memset(&v224, 0, sizeof(v224));
    v159 = -2.0;
  }
  v160 = [(id)v207 positionRowWithFrame:CGRectMake(1.0f, (float)((float)(v30 + 4.0) + 2.0), v159, v203)];
  v207->_positionRow = v160;
  objc_msgSend(v207->_mediaContainer, "addSubview:", v160);
  v161 = [(id)v207 sliderRowNamed:@"Volume" frame:CGRectMake(8.0f, v27, (float)(width + -16.0), v15) fallback:@selector(volumeChanged:)];
  v207->_volumeRow = v161;
  v162 = objc_msgSend(v161, "subviews");
  v163 = objc_msgSend(v162, "objectAtIndex:", 1);
  v164 = (UISlider *)objc_msgSend(v163, "retain");
  v165 = v207->_panel;
  volumeRow = v207->_volumeRow;
  v207->_volume = v164;
  objc_msgSend(v165, "addSubview:", volumeRow);
  v167 = 0;
  v168 = objc_msgSend([NSArray class], "arrayWithObjects:", @"flashlight", @"clock", @"calculator", @"camera", 0);
  v169 = objc_msgSend([UIView class], "alloc");
  v170 = [(id)v169 initWithFrame:CGRectMake(10.0f, v202, (float)(width + -20.0), v204)];
  v171 = objc_msgSend(v170, "autorelease");
  v207->_bottomBar = v171;
  v172 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v171, "setBackgroundColor:", v172);
  objc_msgSend(v171, "setOpaque:", 0);
  objc_msgSend(v207->_panel, "addSubview:", v171);
  v173 = 0.0;
  v174 = &flt_C48C;
  v175 = 0.0;
  if ( panelHeight < 350.0 )
  {
    v66 = 4.0;
    v174 = &flt_C490;
  }
  v176 = *v174;
  if ( v171 != NULL )
  {
    objc_msgSend_stret(&v224, v171, "bounds");
    v175 = v224.size.width;
  }
  if ( panelHeight < 350.0 )
    v173 = 1.0;
  v219 = floorf(v173);
  do
  {
    v177 = objc_msgSend(v168, "objectAtIndex:", v167);
    v178 = sel_registerName("openShortcut:");
    if ( v167 == 0 )
      v178 = sel_registerName("flashlightPressed:");
    v179 = NULL;
    if ( v167 == 0 )
      v179 = @"com.controlsix.flashlight";
    v180 = v168;
    v181 = [(id)v207 switchButton:v179 title:v177 frame:CGRectMake((float)(v66 + (float)((float)v167 * (float)((float)((float)(v175 - (float)(v66 + v66)) - v176) / 3.0))), v219, v176, v176) action:v178];
    objc_msgSend(v181, "setTag:", v167);
    v182 = v181;
    v168 = v180;
    objc_msgSend(v171, "addSubview:", v182);
    ++v167;
  }
  while ( v167 != 4 );
  v183 = objc_msgSend([UIView class], "alloc");
  v184 = [(id)v183 initWithFrame:CGRectMake(16.0f, (float)((float)(v204 + v202) + 4.0), (float)(width + -32.0), 32.0f)];
  v207->_torchLevelRow = objc_msgSend(v184, "autorelease");
  v185 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v207->_torchLevelRow, "setBackgroundColor:", v185);
  objc_msgSend(v207->_torchLevelRow, "setHidden:", 1);
  [(id)v207->_torchLevelRow setAlpha:0.0f];
  objc_msgSend(v207->_panel, "addSubview:", v207->_torchLevelRow);
  v186 = objc_msgSend([UILabel class], "alloc");
  v187 = [(id)v186 initWithFrame:CGRectMake(0.0f, 0.0f, 42.0f, 32.0f)];
  v188 = objc_msgSend(v187, "autorelease");
  objc_msgSend(v188, "setText:", @"Torch");
  v189 = [(id)[UIFont class] boldSystemFontOfSize:11.0f];
  objc_msgSend(v188, "setFont:", v189);
  v190 = [(id)[UIColor class] colorWithWhite:1.0f alpha:0.64999998f];
  objc_msgSend(v188, "setTextColor:", v190);
  v191 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v188, "setBackgroundColor:", v191);
  objc_msgSend(v207->_torchLevelRow, "addSubview:", v188);
  torchLevelRow = (const char *)v207->_torchLevelRow;
  if ( torchLevelRow != NULL )
  {
    objc_msgSend_stret(&v224, torchLevelRow, "bounds");
    v193 = [(id)v207 sliderWithFrame:CGRectMake(44.0f, 0.0f, (float)(v224.size.width + -72.0), 32.0f) action:@selector(torchLevelChanged:)];
  }
  else
  {
    memset(&v224, 0, sizeof(v224));
    v193 = [(id)v207 sliderWithFrame:CGRectMake(44.0f, 0.0f, -72.0f, 32.0f) action:@selector(torchLevelChanged:)];
  }
  v207->_torchLevelSlider = v193;
  [(id)v193 setMinimumValue:1.0f];
  [(id)v207->_torchLevelSlider setMaximumValue:4.0f];
  [(id)v207->_torchLevelSlider setValue:3.0f];
  objc_msgSend(v207->_torchLevelSlider, "setAccessibilityLabel:", @"Flashlight brightness");
  objc_msgSend(v207->_torchLevelSlider, "addTarget:action:forControlEvents:", v207, @selector(torchLevelEnded:), 448);
  objc_msgSend(v207->_torchLevelRow, "addSubview:", v207->_torchLevelSlider);
  v194 = objc_msgSend([UILabel class], "alloc");
  v195 = (const char *)v207->_torchLevelRow;
  v196 = v194;
  if ( v195 != NULL )
  {
    objc_msgSend_stret(&v224, v195, "bounds");
    v197 = [(id)v196 initWithFrame:CGRectMake((float)(v224.size.width + -24.0), 0.0f, 24.0f, 32.0f)];
  }
  else
  {
    memset(&v224, 0, sizeof(v224));
    v197 = [(id)v194 initWithFrame:CGRectMake(-24.0f, 0.0f, 24.0f, 32.0f)];
  }
  v207->_torchLevelLabel = objc_msgSend(v197, "autorelease");
  v198 = [(id)[UIFont class] boldSystemFontOfSize:12.0f];
  objc_msgSend(v207->_torchLevelLabel, "setFont:", v198);
  objc_msgSend(v207->_torchLevelLabel, "setTextAlignment:", 1);
  v199 = objc_msgSend([UIColor class], "whiteColor");
  objc_msgSend(v207->_torchLevelLabel, "setTextColor:", v199);
  v200 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v207->_torchLevelLabel, "setBackgroundColor:", v200);
  objc_msgSend(v207->_torchLevelRow, "addSubview:", v207->_torchLevelLabel);
  objc_msgSend(v207, "showAppCloseDrawer");
}

- (void)install {
  if (_window)
    return;

  UIScreen *screen = [UIScreen mainScreen];
  SEL wantsDimming = @selector(wantsSoftwareDimming);
  SEL setDimming = @selector(setWantsSoftwareDimming:);
  if ([screen respondsToSelector:wantsDimming] && [screen respondsToSelector:setDimming] &&
      ((BOOL (*)(id, SEL))objc_msgSend)(screen, wantsDimming))
    ((void (*)(id, SEL, BOOL))objc_msgSend)(screen, setDimming, NO);

  CFStringRef domain = CFSTR("com.controlsix.ios6");
  float strength = 0.5f;
  CFPropertyListRef stored = CFPreferencesCopyAppValue(CFSTR("ExtraDimStrength"), domain);
  if (stored) {
    if (CFGetTypeID(stored) == CFNumberGetTypeID())
      CFNumberGetValue(stored, kCFNumberFloatType, &strength);
    CFRelease(stored);
  }
  _extraDimStrength = isfinite(strength) ? fminf(0.75f, fmaxf(0.1f, strength)) : 0.5f;
  stored = CFPreferencesCopyAppValue(CFSTR("ExtraDimEnabled"), domain);
  if (stored) {
    _extraDimEnabled = CFGetTypeID(stored) == CFBooleanGetTypeID() && CFBooleanGetValue(stored);
    CFRelease(stored);
    if (_extraDimEnabled && !sub_69CC()) {
      _extraDimEnabled = NO;
      CFPreferencesSetAppValue(CFSTR("ExtraDimEnabled"), kCFBooleanFalse, domain);
      CFPreferencesAppSynchronize(domain);
    }
  }

  _brightnessMinimumPromptArmed = YES;
  CGRect bounds = [self screenBounds];
  _panelHeight = [self desiredPanelHeight];
  CGFloat width = [self desiredPanelWidthForScreen:bounds];
  _window = [[CSPanelWindow alloc] initWithFrame:bounds];
  _window.windowLevel = 2095.0f;
  _window.backgroundColor = [UIColor clearColor];
  _window.hidden = YES;

  _dimmer = [[UIView alloc] initWithFrame:bounds];
  _dimmer.backgroundColor = [UIColor blackColor];
  _dimmer.alpha = 0.0f;
  [_window addSubview:_dimmer];
  UITapGestureRecognizer *tap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(closeFromTap:)];
  [_dimmer addGestureRecognizer:tap];
  [tap release];

  CGRect frame = CGRectMake(floorf((bounds.size.width - width) * 0.5f),
                            bounds.size.height - _panelHeight, width, _panelHeight + 10.0f);
  _panel = [[CSPanelView alloc] initWithFrame:frame];
  SEL linenColor = @selector(scrollViewTexturedBackgroundColor);
  _panel.backgroundColor = [UIColor respondsToSelector:linenColor]
    ? [UIColor performSelector:linenColor] : [UIColor blackColor];
  _panel.opaque = NO;
  _panel.layer.shadowColor = [UIColor blackColor].CGColor;
  _panel.layer.shadowOpacity = 0.86f;
  _panel.layer.shadowRadius = 9.0f;
  _panel.layer.shadowOffset = CGSizeMake(0.0f, -3.0f);
  _panel.layer.shadowPath = [UIBezierPath bezierPathWithRect:_panel.bounds].CGPath;
  [_window addSubview:_panel];
  [self buildContents];
  [self refreshScreenRecordingButton];
  [self setVisible:0.0f];

  _panelPan = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(handlePan:)];
  _panelPan.cancelsTouchesInView = NO;
  _panelPan.delaysTouchesBegan = NO;
  _panelPan.maximumNumberOfTouches = 1;
  _panelPan.delegate = (id<UIGestureRecognizerDelegate>)self;
  [_window addGestureRecognizer:_panelPan];
  [self attachEdgeRecognizers];

  NSNotificationCenter *center = [NSNotificationCenter defaultCenter];
  [center addObserver:self selector:@selector(systemWindowChanged:) name:UIWindowDidBecomeVisibleNotification object:nil];
  [center addObserver:self selector:@selector(systemWindowChanged:) name:UIWindowDidBecomeKeyNotification object:nil];
  NSArray *mediaNotifications = [NSArray arrayWithObjects:@"SBMediaNowPlayingChangedNotification",
    @"SBMediaPlaybackStateChangedNotification", @"SBMediaNowPlayingAppChangedNotification", nil];
  for (NSString *name in mediaNotifications)
    [center addObserver:self selector:@selector(mediaStateChanged:) name:name object:nil];
  [center addObserver:self selector:@selector(extraDimClockChanged:) name:UIApplicationSignificantTimeChangeNotification object:nil];
  [center addObserver:self selector:@selector(volumeStateChanged:) name:@"AVSystemController_SystemVolumeDidChangeNotification" object:nil];
  if (UIScreenBrightnessDidChangeNotification)
    [center addObserver:self selector:@selector(brightnessStateChanged:) name:UIScreenBrightnessDidChangeNotification object:nil];

  int token;
  uint32_t status = notify_register_dispatch("com.controlsix.ios6/media/playback-changed", &token,
    dispatch_get_main_queue(), ^(int ignored) { [self backgroundPlaybackStateChanged]; });
  if (status != NOTIFY_STATUS_OK)
    NSLog(@"ControlSix: playback notification registration failed (%u)", status);
  const char *recorderNotifications[] = {"com.legacyios.screenrecorder.started", "com.legacyios.screenrecorder.stopped"};
  for (unsigned int i = 0; i < sizeof(recorderNotifications) / sizeof(recorderNotifications[0]); ++i) {
    status = notify_register_dispatch(recorderNotifications[i], &token, dispatch_get_main_queue(),
      ^(int ignored) { [self refreshScreenRecordingButton]; });
    if (status != NOTIFY_STATUS_OK)
      NSLog(@"ControlSix: recorder notification registration failed (%u)", status);
  }

  [self scheduleNextExtraDimBoundary];
  if (_extraDimEnabled) {
    _brightness.value = _brightness.minimumValue;
    [self restoreExtraDimmingAfterWake];
  }
}

- (void)attachEdgeRecognizers {
  for (UIWindow *window in [[UIApplication sharedApplication] windows]) {
    if (window == _window)
      continue;
    [[CSHomeNotificationCenter shared] attachToWindow:window];
    if (objc_getAssociatedObject(window, &byte_2BEE8))
      continue;

    CSEdgePanGestureRecognizer *pan = [[CSEdgePanGestureRecognizer alloc]
      initWithTarget:self action:@selector(handlePan:)];
    pan.cancelsTouchesInView = YES;
    pan.delaysTouchesBegan = YES;
    pan.maximumNumberOfTouches = 1;
    pan.delegate = (id<UIGestureRecognizerDelegate>)self;
    [window addGestureRecognizer:pan];
    objc_setAssociatedObject(window, &byte_2BEE8, pan, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [pan release];
  }
}

- (void)systemWindowChanged:(id)a3 {
  objc_msgSend(self, "attachEdgeRecognizers");
}

- (void)mediaStateChanged:(id)a3 {
  uint32_t v4[6]; 

  if ( objc_msgSend([NSThread class], "isMainThread") )
  {
    objc_msgSend(self, "backgroundPlaybackStateChanged");
    objc_msgSend(self, "invalidateMusicShuffleCacheIfNeeded");
    if ( objc_msgSend(self->_window, "isHidden") == NULL )
      objc_msgSend(self, "refreshMedia");
  }
  else
  {
    v4[3] = sub_DDFE;
    v4[4] = &dword_28300;
    v4[5] = self;
    v4[2] = 0;
    v4[0] = _NSConcreteStackBlock;
    v4[1] = -1040187392;
    dispatch_async(&_dispatch_main_q, (dispatch_block_t)v4);
  }
}

- (void)volumeStateChanged:(id)a3 {
  UISlider *volume; 
  float v5; 
  float v6; 

  if ( self->_open != 0 )
  {
    volume = self->_volume;
    if ( volume != NULL )
    {
      v6 = 0.0;
      if ( objc_msgSend(volume, "isTracking") == NULL
        && sub_DEA8((int)@"Audio/Video", (int)&v6) != NULL )
      {
        v5 = 0.0;
        if ( v6 > 0.0 )
          v5 = v6;
        if ( v5 > 1.0 )
          v5 = 1.0;
        objc_msgSend(self->_volume, "setValue:", v5);
      }
      objc_msgSend(self, "refreshExpandedSettings");
    }
  }
}

- (void)reapplyExtraDimmingIfNeeded {
  objc_msgSend(self, "enforceExtraDimSchedule");
  if ( self->_extraDimEnabled != 0 && self->_reapplyingExtraDim == 0 )
  {
    self->_reapplyingExtraDim = 1;
    objc_msgSend(self, "setExtraDimmingVisible:", 1);
    self->_reapplyingExtraDim = 0;
  }
}

- (void)restoreExtraDimmingAfterWake {
  CSExtraDimWindow *extraDimWindow; 
  CALayer *v4; 
  CSPanelWindow *window; 
  float v6; 

  objc_msgSend(self, "enforceExtraDimSchedule");
  objc_msgSend(self, "scheduleNextExtraDimBoundary");
  if ( self->_extraDimEnabled != 0 && self->_reapplyingExtraDim == 0 )
  {
    extraDimWindow = self->_extraDimWindow;
    self->_reapplyingExtraDim = 1;
    if ( extraDimWindow != NULL
      || (objc_msgSend(self, "setExtraDimmingVisible:", 1), self->_extraDimWindow != NULL) )
    {
      v4 = objc_msgSend(self->_extraDimView, "layer");
      objc_msgSend(v4, "removeAllAnimations");
      objc_msgSend(self->_extraDimView, "setAlpha:", self->_extraDimStrength);
      objc_msgSend(self->_extraDimWindow, "setHidden:", 1);
      window = self->_window;
      if ( window != NULL )
      {
        v6 = cs_coerce_float(objc_msgSend(window, "windowLevel")) + 0.5;
        objc_msgSend(self->_extraDimWindow, "setWindowLevel:", v6);
      }
      else
      {
        objc_msgSend(self->_extraDimWindow, "setWindowLevel:", 1157822464);
      }
      objc_msgSend(self->_extraDimWindow, "setHidden:", 0);
    }
    self->_reapplyingExtraDim = 0;
  }
}

- (void)brightnessStateChanged:(id)a3 {
  id v4; 
  UIScreen *v5; 

  objc_msgSend(self, "reapplyExtraDimmingIfNeeded");
  if ( self->_open != 0 && objc_msgSend(self->_brightness, "isTracking") == NULL )
  {
    if ( self->_extraDimEnabled != 0 )
    {
      v4 = NULL;
    }
    else
    {
      v5 = objc_msgSend([UIScreen class], "mainScreen");
      v4 = objc_msgSend(v5, "brightness");
    }
    objc_msgSend(self->_brightness, "setValue:", v4);
  }
}

- (BOOL)gestureRecognizer:(UIPanGestureRecognizer *)pan shouldReceiveTouch:(UITouch *)touch {
  if (objc_getAssociatedObject(pan, &byte_2BEE9))
    return _open && !_appDrawerBusy;
  if (_localDragging && (pan.state == UIGestureRecognizerStateBegan || pan.state == UIGestureRecognizerStateChanged))
    return YES;
  if (pan == _panelPan) {
    if (_open)
      [self keepAwake];
    for (UIView *view = touch.view; view; view = view.superview) {
      if (view == _settingsCard || view == _settingsBackdrop || view == _topScroll ||
          view == _appDrawerScroll || [view isKindOfClass:[UIControl class]])
        return NO;
    }
    return YES;
  }
  if (_open || _remoteDragging || _localDragging || sub_E264() ||
      [UIApplication sharedApplication].statusBarOrientation != UIInterfaceOrientationPortrait ||
      !sub_E4CC(touch, 1, 1))
    return NO;
  pan.delaysTouchesBegan = sub_EA54() != 0;
  return YES;
}

- (BOOL)gestureRecognizerShouldBegin:(UIPanGestureRecognizer *)pan {
  if (objc_getAssociatedObject(pan, &byte_2BEE9)) {
    CGPoint translation = [pan translationInView:pan.view];
    return _open && !_appDrawerBusy && fabsf(translation.y) > 1.25f * fabsf(translation.x);
  }
  if (pan == _panelPan) {
    CGPoint translation = [pan translationInView:pan.view];
    return !_window.hidden && !_remoteDragging && !_localDragging &&
      fabsf(translation.y) > 1.15f * fabsf(translation.x);
  }
  if (_open || _remoteDragging || _localDragging ||
      [UIApplication sharedApplication].statusBarOrientation != UIInterfaceOrientationPortrait)
    return NO;
  CSEdgePanGestureRecognizer *edge = (CSEdgePanGestureRecognizer *)pan;
  return sub_E4CC([edge startingTouch], 1, 0) && [edge hasUpwardIntent];
}

- (BOOL)gestureRecognizer:(id)a3 shouldRecognizeSimultaneouslyWithGestureRecognizer:(id)a4 {
  return 0;
}

- (void)keepAwake {
  CSPanelWindow *window; 
  void (__fastcall *v3)(id, SEL, int); 
  int v4; 
  void (__fastcall *v5)(id, SEL, int); 
  int v6; 
  SEL v7; 
  SEL v8; 
  UIApplication *v10; 
  id v11; 

  v10 = objc_msgSend([UIApplication class], "sharedApplication");
  if ( cs_responds(v10, "resetIdleTimerAndUndim") != NULL )
    objc_msgSend(v10, "performSelector:", @selector(resetIdleTimerAndUndim));
  if ( sub_EA54() != 0 )
  {
    window = self->_window;
    if ( window != NULL && objc_msgSend(window, "isHidden") == NULL )
    {
      v11 = sub_EE5C();
      v7 = @selector(restartDimTimer:);
      if ( cs_responds_sel(v11, v7) != NULL
        && (v3 = (void (__fastcall *)(id, SEL, int))objc_msgSend(v11, "methodForSelector:", v7)) != NULL )
      {
        v3(v11, v7, 1092616192);
        v4 = 0;
      }
      else
      {
        v4 = 1;
      }
      v6 = v4;
      v8 = @selector(preventIdleSleepForNumberOfSeconds:);
      if ( cs_responds_sel(v11, v8) != NULL
        && (v5 = (void (__fastcall *)(id, SEL, int))objc_msgSend(v11, "methodForSelector:", v8)) != NULL )
      {
        v5(v11, v8, 1092616192);
      }
      else if ( v6 != 0 )
      {
        return;
      }
      self->_lockScreenAwakeActive = 1;
    }
  }
}

- (void)releaseLockScreenAwake {
  SEL v2; 
  SEL v3; 
  id v4; 

  if ( self->_lockScreenAwakeActive != 0 )
  {
    self->_lockScreenAwakeActive = 0;
    v4 = sub_EE5C();
    v2 = @selector(allowIdleSleep);
    if ( objc_msgSend(v4, "respondsToSelector:", v2) != NULL )
      objc_msgSend(v4, "performSelector:", v2);
    v3 = @selector(restartDimTimer);
    if ( sub_EA54() != 0 && objc_msgSend(v4, "respondsToSelector:", v3) != NULL )
      objc_msgSend(v4, "performSelector:", v3);
  }
}

- (void)setVisible:(float)a3 {
  float panelHeight; 
  float v4; 
  float v6; 
  CGAffineTransform v7; 

  panelHeight = self->_panelHeight;
  v4 = a3;
  if ( a3 < 0.0 )
    v4 = 0.0;
  if ( v4 > (float)(panelHeight + 10.0) )
    v4 = panelHeight + 10.0;
  v7 = CGAffineTransformMakeTranslation(0.0, panelHeight - v4);
  self->_panel.transform = v7;
  v6 = v4 / self->_panelHeight;
  if ( v6 > 1.0 )
    v6 = 1.0;
  self->_dimmer.alpha = v6 * 0.45f;
}

- (float)visible {
  CSPanelView *panel; 
  float panelHeight; 
  float v4; 
  float v6[6]; 

  panel = self->_panel;
  panelHeight = self->_panelHeight;
  if ( panel != NULL )
  {
    objc_msgSend_stret(v6, panel, "transform");
    v4 = v6[5];
  }
  else
  {
    v4 = 0.0;
  }
  return panelHeight - v4;
}

- (void)updateSwitchButton:(id)a3 active:(BOOL)a4 {
  int v4; 
  id AssociatedObject; 
  CFStringRef v7; 
  id v8; 
  int v9; 
  UIImage *v10; 
  id v11; 
  id v12; 
  id v13; 
  UIColor *v14; 
  CGColorRef v15; 
  id v16; 
  id v17; 
  CGFloat height; 
  id v19; 
  id v20; 
  float v21; 
  id v22; 
  id v23; 
  int *v24; 
  id v25; 
  id v26; 
  uint64_t v27[2]; 

  v4 = a4;
  AssociatedObject = objc_getAssociatedObject(a3, &byte_2BED9);
  if ( objc_msgSend(AssociatedObject, "isEqualToString:", @"telegacynotifications") != NULL )
  {
    objc_msgSend(a3, "setAccessibilityLabel:", @"Telegacy Notifications");
    v7 = @"On";
    if ( v4 == 0 )
      v7 = @"Off";
    objc_msgSend(a3, "setAccessibilityValue:", v7, @"Off");
  }
  v8 = objc_msgSend(AssociatedObject, "isEqualToString:", @"flashlight");
  if ( AssociatedObject != NULL )
  {
    if ( a3 != NULL )
      objc_msgSend_stret(v27, a3, "bounds");
    else
      memset(v27, 0, sizeof(v27));
    v9 = v4;
    if ( v8 != NULL )
      v9 = 1;
    v10 = sub_79E8(AssociatedObject, v9, 24.0f);
    objc_msgSend(a3, "setImage:forState:", v10, 0);
  }
  if ( v8 != NULL )
  {
    v11 = objc_msgSend(a3, "imageView");
    objc_msgSend(v11, "setClipsToBounds:", 0);
    v12 = objc_msgSend(a3, "imageView");
    v13 = objc_msgSend(v12, "layer");
    objc_msgSend(v13, "setMasksToBounds:", 0);
    v14 = objc_msgSend([UIColor class], "whiteColor");
    v15 = objc_msgSend(v14, "CGColor");
    v16 = objc_msgSend(a3, "imageView");
    v17 = objc_msgSend(v16, "layer");
    objc_msgSend(v17, "setShadowColor:", v15);
    height = CGSizeZero.height;
    v19 = objc_msgSend(a3, "imageView");
    v20 = objc_msgSend(v19, "layer");
    objc_msgSend(v20, "setShadowOffset:", CGSizeZero.width, height);
    v21 = 5.0;
    if ( v4 == 0 )
      v21 = 0.0;
    v22 = objc_msgSend(a3, "imageView");
    v23 = objc_msgSend(v22, "layer");
    objc_msgSend(v23, "setShadowRadius:", v21);
    v24 = &dword_F358;
    if ( v4 == 0 )
      v24 = &dword_F35C;
    v25 = objc_msgSend(a3, "imageView");
    v26 = objc_msgSend(v25, "layer");
    objc_msgSend(v26, "setShadowOpacity:", *v24);
  }
}

- (void)refreshSwitchButtons {
  [self refreshTorchLevelRow];
  SEL torchActive = @selector(isTorchActive);
  if ([_torchDevice respondsToSelector:torchActive])
    _fallbackTorchOn = ((BOOL (*)(id, SEL))objc_msgSend)(_torchDevice, torchActive);
  Class panelClass = objc_getClass("FSSwitchPanel");
  id panel = [panelClass respondsToSelector:@selector(sharedPanel)]
    ? [panelClass performSelector:@selector(sharedPanel)] : nil;
  SEL switchState = @selector(stateForSwitchIdentifier:);
  for (UIButton *button in _switchButtons) {
    NSString *identifier = objc_getAssociatedObject(button, &byte_2BED8);
    BOOL active = NO;
    if ([identifier isEqualToString:@"com.controlsix.flashlight"])
      active = _fallbackTorchOn;
    else if ([identifier isEqualToString:@"com.controlsix.ssh"])
      active = sub_15844("status") == 0;
    else if ([identifier isEqualToString:@"com.controlsix.telegacy-notifications"])
      active = sub_1E6B6((CFStringRef)sub_C80C());
    else if ([panel respondsToSelector:switchState])
      active = ((NSInteger (*)(id, SEL, id))objc_msgSend)(panel, switchState, identifier) == 1;
    [self updateSwitchButton:button active:active];
  }
  return;
}

- (void)refreshCloseAppsButton {
  long long v2; 
  long long v3; 
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  long long v8; 
  long long v9; 
  Class Class; 
  char **v11; 
  id v12; 
  id v13; 
  id v14; 
  id v15; 
  char v16; 
  CFStringRef v17; 
  CSController *v18; 
  UIButton *v19; 
  UIImage *v20; 
  id obj; 
  int v22; 
  id v23; 
  id v24; 
  void *i; 
  id v26; 
  id v27; 
  long long v28; 
  long long v29; 
  long long v30; 
  long long v31; 
  CSController *v32; 
  CFStringRef v33; 
  char v34; 
  SEL closeAppsButton; 
  float v36[17]; 
  long long v37; 
  long long v38; 
  long long v39; 
  long long v40; 
  long long v41; 
  long long v42; 
  long long v43; 
  long long v44; 

  v37 = v2;
  v38 = v3;
  v39 = v4;
  v40 = v5;
  v41 = v6;
  v42 = v7;
  v43 = v8;
  v44 = v9;
  v32 = self;
  if ( self->_closeAppsButton != NULL )
  {
    Class = objc_getClass("SBAppSwitcherModel");
    if ( Class == NULL )
      goto LABEL_20;
    v12 = Class;
    if ( objc_msgSend(Class, "respondsToSelector:", @selector(sharedInstance)) == NULL )
      goto LABEL_20;
    v26 = objc_msgSend(v12, "performSelector:", @selector(sharedInstance));
    if ( cs_responds(v26, "identifiers") == NULL )
      goto LABEL_20;
    v23 = sub_146EE();
    v28 = 0;
    v29 = 0;
    v30 = 0;
    v31 = 0;
    obj = objc_msgSend(v26, "performSelector:", @selector(identifiers));
    v24 = objc_msgSend(obj, "countByEnumeratingWithState:objects:count:", &v28, v36, 16);
    if ( v24 != NULL )
    {
      v22 = *(uint32_t *)v29;
      while ( 2 )
      {
        for ( i = NULL; i != v24; i = (char *)i + 1 )
        {
          if ( *(uint32_t *)v29 != v22 )
            objc_enumerationMutation(obj);
          v27 = *(id *)(cs_hidword(v28) + 4 * (uint32_t)i);
          v13 = objc_msgSend([NSString class], "class");
          v14 = objc_msgSend(v27, "isKindOfClass:", v13);
          v15 = v27;
          if ( v14 == NULL || v27 == NULL )
          {
            if ( objc_msgSend(v27, "respondsToSelector:", @selector(displayIdentifier)) != NULL )
              v15 = objc_msgSend(v27, "performSelector:", @selector(displayIdentifier));
            else
              v15 = NULL;
          }
          if ( !sub_19E6C(v15, v23) )
          {
            v16 = 1;
            v17 = @"Applications Available";
            goto LABEL_21;
          }
        }
        v24 = objc_msgSend(obj, "countByEnumeratingWithState:objects:count:", &v28, v36, 16);
        v16 = 0;
        v17 = @"No Applications";
        v11 = sel_registerName("isKindOfClass:");
        if ( v24 != NULL )
          continue;
        break;
      }
    }
    else
    {
LABEL_20:
      v16 = 0;
      v17 = @"No Applications";
    }
LABEL_21:
    v34 = v16;
    v33 = v17;
    closeAppsButton = v32->_closeAppsButton;
    if ( closeAppsButton != NULL )
      objc_msgSend_stret(v36, closeAppsButton, "bounds", v11);
    else
      memset(v36, 0, 16);
    v18 = v32;
    v19 = v32->_closeAppsButton;
    v20 = sub_79E8(@"closeapps", v34, 24.0f);
    objc_msgSend(v19, "setImage:forState:", v20, 0);
    objc_msgSend(v18->_closeAppsButton, "setAccessibilityLabel:", @"Close Applications");
    objc_msgSend(v18->_closeAppsButton, "setAccessibilityValue:", v33);
  }
}

- (void)refreshScreenRecordingButton {
  UIButton *button = _screenRecordingButton;
  if (!button)
    return;

  BOOL available = cs_recorder_available();
  BOOL recording = available && cs_recorder_recording();
  button.enabled = available;
  [button setImage:sub_79E8(@"screenrecording", recording, 24.0f) forState:UIControlStateNormal];
  button.accessibilityLabel = @"Screen Recording";
  button.accessibilityValue = available ? (recording ? @"Recording" : @"Stopped") : @"ScreenRecorder required";

  if (!_screenRecordingDotLayer) {
    _screenRecordingDotLayer = [CALayer layer];
    _screenRecordingDotLayer.backgroundColor = [UIColor whiteColor].CGColor;
    [button.layer addSublayer:_screenRecordingDotLayer];
  }
  [button layoutIfNeeded];
  CGRect icon = button.imageView.frame;
  CGFloat size = fmaxf(5.0f, floorf(button.bounds.size.width * 0.32f));
  _screenRecordingDotLayer.frame = CGRectMake(CGRectGetMidX(icon) - size * 0.5f,
    CGRectGetMidY(icon) - size * 0.5f, size, size);
  _screenRecordingDotLayer.cornerRadius = size * 0.5f;
  _screenRecordingDotLayer.hidden = !available;
  [_screenRecordingDotLayer removeAnimationForKey:@"controlsix.recordingBlink"];
  _screenRecordingDotLayer.opacity = recording ? 1.0f : 0.35f;
  if (recording && _open) {
    CABasicAnimation *blink = [CABasicAnimation animationWithKeyPath:@"opacity"];
    blink.fromValue = @1.0f;
    blink.toValue = @0.25f;
    blink.duration = 0.6;
    blink.autoreverses = YES;
    blink.repeatCount = HUGE_VALF;
    [_screenRecordingDotLayer addAnimation:blink forKey:@"controlsix.recordingBlink"];
  }
  return;
}

- (void)refreshVoiceRecordingButton {
  long long v2; 
  long long v3; 
  long long v4; 
  int v6; 
  UIButton *voiceRecordingButton; 
  int v8; 
  float width; 
  float v10; 
  UIButton *v11; 
  UIImage *v12; 
  UIImageView *v13; 
  UIButton *v14; 
  CGFloat v15; 
  UIButton *v16; 
  float v17; 
  CGFloat Height; 
  float v19; 
  float MinX; 
  CGFloat MinY; 
  UIColor *v22; 
  CGColorRef v23; 
  CABasicAnimation *v24; 
  NSNumber *v25; 
  NSNumber *v26; 
  CAMediaTimingFunction *v27; 
  CFStringRef v28; 
  CGRect v29; 
  CGRect v30; 
  long long v31; 
  long long v32; 
  long long v33; 
  CGRect rect; 
  CGRect v35; 
  CGRect v36; 
  CGRect v37; 

  v31 = v2;
  v32 = v3;
  v33 = v4;
  if ( self->_voiceRecordingButton != NULL )
  {
    v6 = sub_103D0(81);
    voiceRecordingButton = self->_voiceRecordingButton;
    v8 = v6;
    if ( voiceRecordingButton != NULL )
    {
      objc_msgSend_stret(&v30, voiceRecordingButton, "bounds");
      width = v30.size.width;
    }
    else
    {
      width = 0.0;
      memset(&v30, 0, sizeof(v30));
    }
    v10 = width;
    v11 = self->_voiceRecordingButton;
    v12 = sub_79E8(@"voicerecording", 0, 24.0f);
    objc_msgSend(v11, "setImage:forState:", v12, 0);
    objc_msgSend(self->_voiceRecordingButton, "layoutIfNeeded");
    v13 = objc_msgSend(self->_voiceRecordingButton, "imageView");
    if ( v13 != NULL )
    {
      objc_msgSend_stret(&v30, v13, "frame");
      rect = v30;
    }
    else
    {
      rect.size.height = 0.0;
      rect.size.width = 0.0;
      rect.origin.y = 0.0;
      memset(&v30, 0, sizeof(v30));
      rect.origin.x = 0.0;
    }
    if ( CGRectIsEmpty(rect) )
    {
      v14 = self->_voiceRecordingButton;
      if ( v14 != NULL )
      {
        objc_msgSend_stret(&v29, v14, "bounds");
        v35 = v29;
      }
      else
      {
        v35.size.height = 0.0;
        v35.size.width = 0.0;
        v35.origin.y = 0.0;
        memset(&v29, 0, sizeof(v29));
        v35.origin.x = 0.0;
      }
      v15 = CGRectGetWidth(v35);
      v16 = self->_voiceRecordingButton;
      v17 = (float)(v15 - width) * 0.5;
      if ( v16 != NULL )
      {
        objc_msgSend_stret(&v29, v16, "bounds");
        v37 = v29;
      }
      else
      {
        v37.size.height = 0.0;
        v37.size.width = 0.0;
        v37.origin.y = 0.0;
        memset(&v29, 0, sizeof(v29));
        v37.origin.x = 0.0;
      }
      Height = CGRectGetHeight(v37);
      v30.size.height = width;
      v36.size.height = width;
      v30.size.width = width;
      v19 = Height - width;
      v30.origin.x = v17;
      v36.origin.x = v17;
      v36.origin.y = v19 * 0.5;
      v30.origin.y = v19 * 0.5;
      v36.size.width = v10;
    }
    else
    {
      v36 = v30;
    }
    MinX = CGRectGetMinX(v36);
    MinY = CGRectGetMinY(v30);
    objc_msgSend(self->_voiceRecordingCapsuleLayer, "setFrame:", (float)(MinX + (float)(v10 * 0.39f)), (float)(MinY + (float)(v10 * 0.13f)), (float)(v10 * 0.22f), (float)(v10 * 0.48f));
    objc_msgSend(self->_voiceRecordingCapsuleLayer, "setCornerRadius:", (float)(v10 * 0.11f));
    if ( v8 == 49 )
      v22 = objc_msgSend([UIColor class], "colorWithRed:green:blue:alpha:", 1064682127, 1041865114, 1036831949, 1065353216);
    else
      v22 = objc_msgSend([UIColor class], "whiteColor");
    v23 = objc_msgSend(v22, "CGColor");
    objc_msgSend(self->_voiceRecordingCapsuleLayer, "setBackgroundColor:", v23);
    objc_msgSend(self->_voiceRecordingCapsuleLayer, "removeAnimationForKey:", @"controlsix.voiceBlink");
    if ( v8 == 49 )
    {
      if ( self->_open != 0 )
      {
        objc_msgSend(self->_voiceRecordingCapsuleLayer, "setOpacity:", 1065353216);
        v24 = objc_msgSend([CABasicAnimation class], "animationWithKeyPath:", @"opacity");
        v25 = objc_msgSend([NSNumber class], "numberWithFloat:", 1065353216);
        objc_msgSend(v24, "setFromValue:", v25);
        v26 = objc_msgSend([NSNumber class], "numberWithFloat:", 1043878380);
        objc_msgSend(v24, "setToValue:", v26);
        objc_msgSend(v24, "setDuration:", -1610612736, 1071749529);
        objc_msgSend(v24, "setAutoreverses:", 1);
        objc_msgSend(v24, "setRepeatCount:", 2139095040);
        v27 = objc_msgSend([CAMediaTimingFunction class], "functionWithName:", kCAMediaTimingFunctionEaseInEaseOut);
        objc_msgSend(v24, "setTimingFunction:", v27);
        objc_msgSend(self->_voiceRecordingCapsuleLayer, "addAnimation:forKey:", v24, @"controlsix.voiceBlink");
      }
      else
      {
        objc_msgSend(self->_voiceRecordingCapsuleLayer, "setOpacity:", 1.0);
      }
    }
    else
    {
      objc_msgSend(self->_voiceRecordingCapsuleLayer, "setOpacity:", 1051931443);
    }
    objc_msgSend(self->_voiceRecordingButton, "setAccessibilityLabel:", @"Voice Memo");
    v28 = @"Stopped";
    if ( v8 == 49 )
      v28 = @"Recording";
    objc_msgSend(self->_voiceRecordingButton, "setAccessibilityValue:", v28, @"Recording");
  }
}

- (void)refreshState {
  [self invalidateMusicShuffleCache];
  if (_extraDimEnabled)
    [self reapplyExtraDimmingIfNeeded];
  _brightness.value = _extraDimEnabled ? _brightness.minimumValue : [UIScreen mainScreen].brightness;
  float volume = 0.0f;
  if (sub_DEA8((int)@"Audio/Video", (int)&volume))
    _volume.value = fminf(1.0f, fmaxf(0.0f, volume));
  [self refreshSwitchButtons];
  [self refreshCloseAppsButton];
  [self refreshScreenRecordingButton];
  [self refreshVoiceRecordingButton];
  [self refreshMedia];
  [self showAppCloseDrawer];
  return;
}

- (void)setMediaTitleVisible:(BOOL)a3 animated:(BOOL)a4 {
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  UILabel *mediaTitleLabel; 
  int v10; 
  int v11; 
  int showsMediaTitle; 
  UIView *mediaBar; 
  int v14; 
  UIView *positionRow; 
  id v16; 
  CGFloat MaxY; 
  UIView *mediaContainer; 
  float v19; 
  CGPoint origin; 
  CGSize size; 
  CGPoint v22; 
  CGSize v23; 
  float v24; 
  Block_layout_10A16 v25; 
  uint64_t v26[9]; 
  char v27; 
  long long v28; 
  long long v29; 
  CGRect v30; 
  CGRect v31; 
  long long v32; 
  long long v33; 
  long long v34; 
  long long v35; 
  CGRect rect; 

  v32 = v4;
  v33 = v5;
  v34 = v6;
  v35 = v7;
  mediaTitleLabel = self->_mediaTitleLabel;
  if ( mediaTitleLabel != NULL
    && self->_mediaBar != NULL
    && self->_positionRow != NULL
    && self->_mediaContainer != NULL )
  {
    v10 = a4;
    v11 = (unsigned char)a3;
    if ( self->_mediaTitleVisibilityInitialized != 0 )
    {
      self->_mediaTitleVisibilityInitialized = 1;
      showsMediaTitle = (unsigned char)self->_showsMediaTitle;
      self->_showsMediaTitle = a3;
      if ( showsMediaTitle == (unsigned char)a3 )
        return;
    }
    else
    {
      self->_showsMediaTitle = a3;
      self->_mediaTitleVisibilityInitialized = 1;
    }
    objc_msgSend(mediaTitleLabel, "setHidden:", 0);
    mediaBar = self->_mediaBar;
    if ( mediaBar != NULL )
      objc_msgSend_stret(&v31, mediaBar, "frame");
    else
      memset(&v31, 0, 12);
    v14 = 117;
    if ( v11 == 0 )
      v14 = 118;
    positionRow = self->_positionRow;
    v16 = ((id *)self)[v14];
    cs_lodword(v31.size.height) = v16;
    if ( positionRow != NULL )
    {
      objc_msgSend_stret(&v30, positionRow, "frame");
      rect.size.height = v31.size.height;
    }
    else
    {
      cs_lodword(rect.size.height) = v16;
      memset(&v30, 0, sizeof(v30));
    }
    rect.origin = v31.origin;
    rect.size.width = v31.size.width;
    MaxY = CGRectGetMaxY(rect);
    mediaContainer = self->_mediaContainer;
    v30.origin.y = MaxY + 2.0;
    if ( mediaContainer != NULL )
    {
      objc_msgSend_stret(&v28, mediaContainer, "frame");
    }
    else
    {
      v28 = 0;
      v29 = 0;
    }
    v19 = CGRectGetMaxY(v31);
    if ( self->_showsPosition != 0 )
      v19 = CGRectGetMaxY(v30);
    origin = v30.origin;
    size = v30.size;
    v22 = v31.origin;
    v23 = v31.size;
    v24 = self->_playerCenterY + (float)((float)(v19 + 6.0) * -0.5);
    *((float *)&v29 + 1) = v19 + 6.0;
    cs_hidword(v28) = floorf(v24);
    v26[3] = *(uint64_t *)&v22;
    v26[4] = *(uint64_t *)&v23;
    v26[5] = *(uint64_t *)&origin;
    v26[6] = *(uint64_t *)&size;
    cs_hidword(v26[1]) = sub_10A70;
    cs_lodword(v26[2]) = &dword_28348;
    v26[7] = v28;
    v26[8] = v29;
    v27 = v11;
    cs_hidword(v26[2]) = self;
    cs_lodword(v26[1]) = 0;
    cs_lodword(v26[0]) = _NSConcreteStackBlock;
    cs_hidword(v26[0]) = -1040187392;
    if ( v10 != 0 )
    {
      v25.isa = _NSConcreteStackBlock;
      v25.flags = -1040187392;
      v25.invoke = sub_10B08;
      v25.descriptor = &stru_282D0;
      v25.lvar1 = self;
      v25.reserved = 0;
      objc_msgSend([UIView class], "animateWithDuration:delay:options:animations:completion:", -536870912, 1070512209, 0, 0, 6, v26, &v25);
    }
    else
    {
      sub_10A70((int)v26);
      objc_msgSend(self->_mediaTitleLabel, "setHidden:", v11 == 0);
    }
  }
}

- (void)refreshMedia {
  id v3; 
  void *v4; 
  id v5; 
  CFStringRef v6; 
  UIImage *v7; 
  UIImage *v8; 
  UIImage *v9; 
  UIImage *v10; 
  UIButton *mediaPlayButton; 
  UIButton *v12; 
  UIColor *v13; 
  UIImage *v14; 
  CFStringRef v15; 
  NSCharacterSet *v16; 
  id v17; 
  id v18; 
  int v19; 
  int v20; 
  int v21; 
  int open; 
  unsigned int v23; 
  NSString *mediaAppBundleID; 
  UIButton *mediaAppButton; 
  UIImage *v26; 
  int v27; 
  int v28; 
  uint64_t v29[2]; 

  v3 = (id)sub_10E78();
  v4 = (void *)sub_10ECA();
  if ( v4 != NULL )
  {
    v5 = objc_msgSend(v4, "objectForKey:", @"playing");
    v3 = objc_msgSend(v5, "boolValue");
  }
  if ( self->_mediaPlayButton != NULL )
  {
    v6 = @"pause";
    if ( v3 == NULL )
      v6 = @"play";
    v7 = sub_A1A4(v6, @"");
    v8 = sub_A1A4(v6, @"_p");
    v9 = sub_A1A4(v6, @"_d");
    if ( v7 != NULL )
    {
      v10 = v9;
      objc_msgSend(self->_mediaPlayButton, "setBackgroundImage:forState:", 0, 0);
      objc_msgSend(self->_mediaPlayButton, "setBackgroundImage:forState:", 0, 1);
      objc_msgSend(self->_mediaPlayButton, "setImage:forState:", v7, 0);
      if ( v8 == NULL )
        v8 = v7;
      objc_msgSend(self->_mediaPlayButton, "setImage:forState:", v8, 1);
      if ( v10 == NULL )
        v10 = v7;
      objc_msgSend(self->_mediaPlayButton, "setImage:forState:", v10, 2);
    }
    else
    {
      mediaPlayButton = self->_mediaPlayButton;
      if ( mediaPlayButton != NULL )
      {
        objc_msgSend_stret(v29, mediaPlayButton, "bounds");
        v12 = self->_mediaPlayButton;
      }
      else
      {
        v12 = NULL;
      }
      v13 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 1017370378, 1065353216);
      v14 = sub_A854((int)v6, v13);
      objc_msgSend(v12, "setImage:forState:", v14, 0);
    }
  }
  v15 = sub_CB94();
  objc_msgSend(self->_mediaTitleLabel, "setText:", v15);
  v16 = objc_msgSend([NSCharacterSet class], "whitespaceAndNewlineCharacterSet");
  v17 = objc_msgSend(v15, "stringByTrimmingCharactersInSet:", v16);
  v18 = objc_msgSend(v17, "length");
  v19 = (int)v3;
  v20 = v18 != NULL;
  if ( v3 != NULL )
    v19 = 1;
  v21 = v19 & v20;
  if ( self->_mediaTitleVisibilityInitialized != 0 )
  {
    open = (unsigned char)self->_open;
    if ( self->_open != 0 )
      open = 1;
  }
  else
  {
    open = 0;
  }
  objc_msgSend(self, "refreshShuffleButton");
  v23 = (unsigned int)sub_CF98();
  mediaAppBundleID = self->_mediaAppBundleID;
  if ( (v23 | (unsigned int)mediaAppBundleID) != 0
    && !objc_msgSend(mediaAppBundleID, "isEqualToString:", v23) )
  {
    mediaAppButton = self->_mediaAppButton;
    self->_awaitingSeekConfirmation = 0;
    if ( mediaAppButton != NULL )
      objc_msgSend_stret(v29, mediaAppButton, "bounds");
    else
      memset(v29, 0, sizeof(v29));
    v26 = sub_CA48();
    objc_msgSend(mediaAppButton, "setImage:forState:", v26, 0);
    objc_msgSend(self->_mediaAppBundleID, "release");
    self->_mediaAppBundleID = (NSString *)objc_msgSend((id)v23, "copy");
  }
  objc_msgSend(self, "updatePositionSlider");
  objc_msgSend(self, "setMediaTitleVisible:animated:", v21, open);
  objc_msgSend(self, "refreshBackgroundPlaybackIndicator");
  v27 = v3 == NULL;
  if ( self->_mediaIdleCompact != v27 )
  {
    v28 = self->_open;
    self->_mediaIdleCompact = v27;
    objc_msgSend(self, "updateAdaptivePanelHeightAnimated:", v28);
  }
}

- (void)updatePositionLabelsForValue:(double)elapsed duration:(double)duration {
  _elapsedLabel.text = sub_11030(elapsed, NO);
  _remainingLabel.text = sub_11030(duration - elapsed, YES);
}

- (CGRect)playerContainerFrameForPositionVisible:(BOOL)visible {
  CGRect frame = _mediaContainer.frame;
  UIView *bottomRow = visible ? _positionRow : _mediaBar;
  frame.size.height = CGRectGetMaxY(bottomRow.frame) + 6.0f;
  frame.origin.y = floorf(_playerCenterY - frame.size.height * 0.5f);
  return frame;
}

- (void)setPositionControlsVisible:(BOOL)visible animated:(BOOL)animated {
  if (!_positionRow || !_volumeRow || !_mediaContainer || !_mediaBar)
    return;

  _positionRow.hidden = NO;
  CGRect frame = [self playerContainerFrameForPositionVisible:visible];
  void (^changes)(void) = ^{
    _positionRow.alpha = visible ? 1.0f : 0.0f;
    _mediaContainer.frame = frame;
  };
  if (animated) {
    [UIView animateWithDuration:0.22 delay:0.0 options:UIViewAnimationOptionBeginFromCurrentState
      animations:changes completion:^(BOOL finished) {
        if (finished && !_showsPosition)
          _positionRow.hidden = YES;
      }];
  } else {
    changes();
    _positionRow.hidden = !visible;
  }
}

- (void)updatePositionSliderFromRemoteCache {
  if (!_positionSlider)
    return;

  NSDictionary *remote = (id)sub_10ECA();
  double duration;
  double elapsed;
  BOOL playing;
  if (remote) {
    duration = [[remote objectForKey:@"duration"] doubleValue];
    elapsed = [[remote objectForKey:@"elapsed"] doubleValue];
    playing = [[remote objectForKey:@"playing"] boolValue];
  } else {
    id controller = (id)sub_15190();
    NSDictionary *info = (id)sub_1EB48();
    SEL durationSelector = @selector(trackDuration);
    SEL elapsedSelector = @selector(trackElapsedTime);
    duration = [controller respondsToSelector:durationSelector]
      ? ((double (*)(id, SEL))objc_msgSend)(controller, durationSelector) : NAN;
    if (!isfinite(duration) || duration <= 0.0)
      duration = sub_1F308(info, cs_duration_keys, sizeof(cs_duration_keys) / sizeof(cs_duration_keys[0]));
    elapsed = [controller respondsToSelector:elapsedSelector]
      ? ((double (*)(id, SEL))objc_msgSend)(controller, elapsedSelector) : NAN;
    playing = sub_10E78() != 0;
    if (!isfinite(elapsed)) {
      elapsed = sub_1F308(info, cs_elapsed_keys, sizeof(cs_elapsed_keys) / sizeof(cs_elapsed_keys[0]));
      double rate = sub_1F308(info, cs_rate_keys, sizeof(cs_rate_keys) / sizeof(cs_rate_keys[0]));
      id timestamp = [info objectForKey:@"kMRMediaRemoteNowPlayingInfoTimestamp"];
      if (playing && rate > 0.0 && [timestamp isKindOfClass:[NSDate class]]) {
        NSTimeInterval age = -[timestamp timeIntervalSinceNow];
        if (isfinite(age) && age > 0.0 && age < 86400.0)
          elapsed += age * rate;
      }
    }
  }

  BOOL visible = playing && isfinite(duration) && duration > 1.0 && duration < 8640000.0;
  BOOL initialized = _positionVisibilityInitialized;
  BOOL changed = !initialized || visible != _showsPosition;
  _showsPosition = visible;
  _positionVisibilityInitialized = YES;
  if (changed)
    [self setPositionControlsVisible:visible animated:initialized && _open];
  _positionSlider.userInteractionEnabled = visible;
  id bundle = [remote objectForKey:@"bundle"];
  NSString *seekBundle = visible && [bundle isKindOfClass:[NSString class]] ? [bundle copy] : nil;
  [_seekBundleID release];
  _seekBundleID = seekBundle;
  if (!visible)
    return;

  elapsed = isfinite(elapsed) ? fmin(duration, fmax(0.0, elapsed)) : 0.0;
  if (_awaitingSeekConfirmation) {
    CFTimeInterval age = fmax(0.0, CACurrentMediaTime() - _pendingSeekStartedAt);
    double expected = fmin(duration, _pendingSeekTime + age);
    if (fabs(elapsed - expected) <= 3.0 || age >= 2.5)
      _awaitingSeekConfirmation = NO;
    else
      elapsed = expected;
  }
  _positionSlider.minimumValue = 0.0f;
  _positionSlider.maximumValue = (float)duration;
  if (!_scrubbing && !_positionSlider.tracking) {
    _positionSlider.value = (float)elapsed;
    [self updatePositionLabelsForValue:elapsed duration:duration];
  }
}

- (void)updatePositionSlider {
  if (!_positionSlider)
    return;

  notify_post("com.controlsix.ios6/media/request-status");
  if (!byte_2BF2C) {
    if (!byte_2BF34) {
      byte_2BF34 = 1;
      dword_2BF30 = (uintptr_t)dlopen("/System/Library/PrivateFrameworks/MediaRemote.framework/MediaRemote",
                                   RTLD_LAZY | RTLD_LOCAL);
    }
    void (*readInfo)(dispatch_queue_t, void (^)(CFDictionaryRef)) = dword_2BF30
      ? dlsym((void *)dword_2BF30, "MRMediaRemoteGetNowPlayingInfo") : NULL;
    if (readInfo) {
      byte_2BF2C = 1;
      readInfo(dispatch_get_main_queue(), ^(CFDictionaryRef info) {
        byte_2BF2C = 0;
        NSDictionary *copy = [(NSDictionary *)info copy];
        [(id)dword_2BF28 release];
        dword_2BF28 = (uintptr_t)copy;
        [self updatePositionSliderFromRemoteCache];
      });
    }
  }
  [self updatePositionSliderFromRemoteCache];
}

- (void)positionTick:(id)a3 {
  objc_msgSend(self, "updatePositionSlider");
}

- (void)startPositionTimer {
  [self refreshBackgroundPlaybackIndicator];
  if (!_positionTimer) {
    _positionTimer = [[NSTimer timerWithTimeInterval:1.0 target:self
      selector:@selector(positionTick:) userInfo:nil repeats:YES] retain];
    [[NSRunLoop mainRunLoop] addTimer:_positionTimer forMode:NSRunLoopCommonModes];
  }
  return;
}

- (void)stopPositionTimer {
  objc_msgSend(self, "refreshBackgroundPlaybackIndicator");
  objc_msgSend(self->_positionTimer, "invalidate");
  objc_msgSend(self->_positionTimer, "release");
  self->_positionTimer = NULL;
}

- (void)stopRemoteDrag {
  int known; 
  unsigned int session; 
  unsigned int *retired; 
  int v6; 
  unsigned int retiredIndex; 

  known = self->_remoteReceiver.known;
  self->_remoteReceiver.active = 0;
  self->_remoteDragging = 0;
  if ( known != 0 )
  {
    session = self->_remoteReceiver.session;
    if ( session != 0 )
    {
      retired = self->_remoteReceiver.retired;
      v6 = 0;
      while ( retired[v6] != session )
      {
        if ( ++v6 == 8 )
        {
          retiredIndex = self->_remoteReceiver.retiredIndex;
          retired[retiredIndex & 7] = session;
          self->_remoteReceiver.retiredIndex = retiredIndex + 1;
          break;
        }
      }
    }
  }
  objc_msgSend(self->_remoteWatchdog, "invalidate");
  objc_msgSend(self->_remoteWatchdog, "release");
  self->_remoteWatchdog = NULL;
}

- (float)capturePanelMotion {
  CGFloat visible = [self visible];
  CALayer *layer = _panel.layer;
  CALayer *presentation = [layer presentationLayer];
  if (presentation && [[layer animationKeys] count])
    visible = _panelHeight - presentation.transform.m42;
  ++_motionSerial;
  [layer removeAllAnimations];
  [_dimmer.layer removeAllAnimations];
  [self setVisible:visible];
  return visible;
}

- (void)keepAwakeDuringDrag {
  CFTimeInterval v3; 

  v3 = CACurrentMediaTime();
  if ( v3 - self->_lastDragAwakeAt >= 0.3 )
  {
    self->_lastDragAwakeAt = v3;
    objc_msgSend(self, "keepAwake");
  }
}

- (void)openAnimated:(BOOL)animated {
  if (sub_E264() || sub_12128()) {
    [self dismissForSystemUI];
    return;
  }
  BOOL dragging = _localDragging || _remoteDragging;
  CGFloat visible = [self capturePanelMotion];
  [self stopRemoteDrag];
  _open = YES;
  _localDragging = NO;
  _window.hidden = NO;
  [self keepAwake];
  if (dragging) {
    [self refreshScreenRecordingButton];
    [self refreshVoiceRecordingButton];
  } else {
    [self refreshState];
  }
  [self refreshTorchLevelRow];
  [self startPositionTimer];
  unsigned int serial = ++_motionSerial;
  if (animated) {
    NSTimeInterval duration = visible >= _panelHeight - 1.0f ? 0.12 : 0.25;
    [UIView animateWithDuration:duration delay:0.0
      options:UIViewAnimationOptionBeginFromCurrentState | UIViewAnimationOptionAllowUserInteraction
      animations:^{ [self setVisible:_panelHeight + 10.0f]; }
      completion:^(BOOL finished) {
        if (finished && _open && _motionSerial == serial)
          [UIView animateWithDuration:0.12 animations:^{ [self setVisible:_panelHeight]; }];
      }];
  } else {
    [self setVisible:_panelHeight];
  }
  return;
}

- (void)closeAnimated:(BOOL)animated {
  if (!animated)
    _window.hidden = YES;
  [self capturePanelMotion];
  [self stopRemoteDrag];
  _open = NO;
  _localDragging = NO;
  [self cancelAppDrawerClosing];
  [self dismissExpandedSettingsAnimated:NO];
  unsigned int serial = ++_motionSerial;
  [self endBrightnessTransaction];
  [_screenRecordingDotLayer removeAnimationForKey:@"controlsix.recordingBlink"];
  [_voiceRecordingCapsuleLayer removeAnimationForKey:@"controlsix.voiceBlink"];
  [self releaseLockScreenAwake];
  [self stopPositionTimer];
  if (animated) {
    [UIView animateWithDuration:0.19 delay:0.0
      options:UIViewAnimationOptionBeginFromCurrentState | UIViewAnimationOptionAllowUserInteraction
      animations:^{ [self setVisible:0.0f]; }
      completion:^(BOOL finished) {
        if (finished && _motionSerial == serial && !_open && !_remoteDragging && !_localDragging)
          _window.hidden = YES;
      }];
  } else {
    [self setVisible:0.0f];
  }
  return;
}

- (void)dismissForSystemUI {
  CSPanelWindow *window; 

  window = self->_window;
  if ( window != NULL
    && (objc_msgSend(window, "isHidden") == NULL || objc_msgSend(self, "isOpen") != 0) )
  {
    objc_msgSend(self->_window, "setHidden:", 1);
    objc_msgSend(self, "closeAnimated:", 0);
  }
}

- (void)closeFromTap:(id)a3 {
  long long v3; 
  long long v4; 
  CSPanelView *panel; 
  CSPanelView *v8; 
  float v9; 
  float v10; 
  float v11; 
  CSPanelView *v12; 
  CSPanelView *v13; 
  CGFloat v14; 
  CSPanelView *v15; 
  CGFloat v16; 
  uint8_t v17[12]; 
  CGFloat v18; 
  CGPoint point; 
  float v20[6]; 
  long long v21; 
  long long v22; 
  long long v23; 
  long long v24; 
  CGRect rect; 

  v23 = v3;
  v24 = v4;
  panel = self->_panel;
  if ( panel != NULL )
  {
    objc_msgSend_stret(&v21, panel, "frame");
    v8 = self->_panel;
    v9 = *((float *)&v21 + 1);
    if ( v8 != NULL )
    {
      objc_msgSend_stret(v20, v8, "transform");
      v10 = v20[5];
    }
    else
    {
      v10 = 0.0;
    }
  }
  else
  {
    v10 = 0.0;
    v9 = 0.0;
  }
  if ( a3 != NULL )
    objc_msgSend_stret(&point, a3, "locationInView:", self->_window);
  else
    point = CGPointZero;
  v11 = v9 + v10;
  v12 = self->_panel;
  if ( v12 == NULL )
  {
    v14 = 0.0;
    memset(v20, 0, 16);
    goto LABEL_14;
  }
  objc_msgSend_stret(v20, v12, "frame");
  v13 = self->_panel;
  v14 = v20[0];
  if ( v13 == NULL )
  {
LABEL_14:
    v16 = 0.0;
    v21 = 0;
    v22 = 0;
    goto LABEL_15;
  }
  objc_msgSend_stret(&v21, v13, "bounds");
  v15 = self->_panel;
  v16 = *(float *)&v22;
  if ( v15 != NULL )
  {
    objc_msgSend_stret(v17, v15, "bounds");
    rect.size.height = v18;
    goto LABEL_16;
  }
LABEL_15:
  rect.size.height = 0.0;
LABEL_16:
  rect.origin.y = v11;
  rect.origin.x = v14;
  rect.size.width = v16;
  if ( !CGRectContainsPoint(rect, point) )
    objc_msgSend(self, "closeAnimated:", 1);
}

- (void)handlePan:(UIPanGestureRecognizer *)pan {
  if (sub_E264() || sub_12128()) {
    [self dismissForSystemUI];
    return;
  }
  UIGestureRecognizerState state = pan.state;
  if (pan != _panelPan && state == UIGestureRecognizerStateBegan) {
    CSEdgePanGestureRecognizer *edge = (CSEdgePanGestureRecognizer *)pan;
    if (_open || _remoteDragging || _localDragging || !sub_E4CC([edge startingTouch], 1, 0))
      return;
  }
  if ([UIApplication sharedApplication].statusBarOrientation != UIInterfaceOrientationPortrait) {
    if (_localDragging)
      [self closeAnimated:NO];
    return;
  }
  CGFloat distance = [pan isKindOfClass:[CSEdgePanGestureRecognizer class]]
    ? [(CSEdgePanGestureRecognizer *)pan edgeDisplacement].y : [pan translationInView:pan.view].y;
  switch (state) {
    case UIGestureRecognizerStateBegan: {
      _localDragWasOpen = _open;
      _dragStart = [self capturePanelMotion];
      BOOL hidden = _window.hidden;
      _window.hidden = NO;
      _localDragging = YES;
      [self setVisible:_dragStart - distance];
      [self keepAwake];
      if (hidden)
        [self refreshState];
      break;
    }
    case UIGestureRecognizerStateChanged:
      if (_localDragging) {
        [self setVisible:_dragStart - distance];
        [self keepAwakeDuringDrag];
      }
      break;
    case UIGestureRecognizerStateEnded:
      if (_localDragging) {
        [self setVisible:_dragStart - distance];
        [self settleFrom:_dragStart velocity:[pan velocityInView:pan.view].y];
      }
      break;
    case UIGestureRecognizerStateCancelled:
    case UIGestureRecognizerStateFailed:
      if (_localDragging) {
        if (_localDragWasOpen)
          [self openAnimated:YES];
        else
          [self closeAnimated:YES];
      }
      break;
    default:
      break;
  }
  return;
}

- (void)remoteWatchdogTick:(id)a3 {
  if ( self->_remoteDragging != 0 && CACurrentMediaTime() - self->_remoteLastPacketAt > 1.2 )
    objc_msgSend(self, "closeAnimated:", 1);
}

- (void)receiveRemoteDrag:(unsigned long long)a3 {
  unsigned int v4; 
  unsigned int v5; 
  float v6; 
  float v7; 
  unsigned int v8; 
  int v9; 
  unsigned short v10; 
  unsigned int *retired; 
  int v12; 
  unsigned int v13; 
  int v14; 
  int v15; 
  unsigned int *v16; 
  unsigned int v17; 
  int v18; 
  int v19; 
  unsigned int *v20; 
  unsigned int v21; 
  int v22; 
  UIApplication *v23; 
  id v24; 
  void *v25; 
  id v26; 
  int v27; 
  unsigned int v28; 
  id v29; 
  int known; 
  unsigned int session; 
  unsigned int *v32; 
  int v33; 
  UIApplication *v34; 
  double v35; 
  NSTimer *remoteWatchdog; 
  NSTimer *v37; 
  NSRunLoop *v38; 
  float v39; 
  int v40; 
  int v41; 
  int v42; 
  unsigned int retiredIndex; 
  id v44; 
  CSPanelWindow *window; 
  unsigned int v46; 
  float v47; 

  v4 = cs_hidword(a3);
  v5 = a3;
  v6 = (float)(((unsigned int)a3 >> 20) & 3LL) * 0.25;
  if ( cs_hidword(a3) == 0 )
    v6 = 0.0;
  v7 = (float)(unsigned short)a3;
  v8 = WORD1(a3) & 3;
  if ( cs_hidword(a3) != 0 )
  {
    v9 = (long long)a3 >> 22;
    v10 = v5 >> 22;
    if ( self->_remoteReceiver.known == 0 || self->_remoteReceiver.session != cs_hidword(a3) )
    {
      if ( self->_remoteReceiver.active == 0 )
      {
        retired = self->_remoteReceiver.retired;
        v12 = 0;
        while ( retired[v12] != v4 )
        {
          if ( ++v12 == 8 )
          {
            self->_remoteReceiver.known = 1;
            self->_remoteReceiver.sequence = v10;
            self->_remoteReceiver.session = v4;
            if ( v8 != 0 )
            {
              self->_remoteReceiver.active = 1;
              v13 = 3;
              goto LABEL_18;
            }
            v27 = 0;
            self->_remoteReceiver.active = 0;
            while ( retired[v27] != v4 )
            {
              if ( ++v27 == 8 )
              {
                v28 = self->_remoteReceiver.retiredIndex + 1;
                retired[self->_remoteReceiver.retiredIndex & 7] = v4;
LABEL_81:
                self->_remoteReceiver.retiredIndex = v28;
                return;
              }
            }
            return;
          }
        }
      }
      return;
    }
    if ( self->_remoteReceiver.active == 0 || (((uint16_t)v9 - self->_remoteReceiver.sequence) & 0x3FFu) - 1 > 0x1FE )
      return;
    self->_remoteReceiver.sequence = v10;
  }
  else
  {
    if ( self->_remoteReceiver.active == 0 )
    {
      if ( v8 != 1 )
        return;
      v47 = (float)(unsigned short)a3;
      self->_remoteReceiver.active = 1;
      v13 = 3;
      self->_remoteReceiver.known = 1;
      self->_remoteReceiver.session = 0;
LABEL_39:
      v23 = objc_msgSend([UIApplication class], "sharedApplication");
      if ( objc_msgSend(v23, "respondsToSelector:", @selector(_accessibilityFrontMostApplication)) != NULL )
      {
        v46 = v13;
        if ( objc_msgSend(v23, "respondsToSelector:", @selector(_accessibilityFrontMostApplication)) == NULL )
          goto LABEL_54;
        v24 = objc_msgSend(v23, "performSelector:", @selector(_accessibilityFrontMostApplication));
        if ( v24 == NULL )
          goto LABEL_54;
        v25 = v24;
        if ( objc_msgSend(v24, "respondsToSelector:", @selector(displayIdentifier)) == NULL
          || (v26 = objc_msgSend(v25, "performSelector:", @selector(displayIdentifier))) == NULL )
        {
          if ( objc_msgSend(v25, "respondsToSelector:", @selector(bundleIdentifier)) != NULL )
            v26 = objc_msgSend(v25, "performSelector:", @selector(bundleIdentifier));
          else
            v26 = NULL;
        }
        v29 = objc_msgSend([NSString class], "class");
        if ( objc_msgSend(v26, "isKindOfClass:", v29) != NULL
          && objc_msgSend(v26, "isEqualToString:", @"com.apple.springboard") != NULL )
        {
LABEL_54:
          known = self->_remoteReceiver.known;
          self->_remoteReceiver.active = 0;
          if ( known != 0 )
          {
            session = self->_remoteReceiver.session;
            if ( session != 0 )
            {
              v32 = self->_remoteReceiver.retired;
              v33 = 0;
              while ( v32[v33] != session )
              {
                if ( ++v33 == 8 )
                {
LABEL_80:
                  retiredIndex = self->_remoteReceiver.retiredIndex;
                  v32[retiredIndex & 7] = session;
                  v28 = retiredIndex + 1;
                  goto LABEL_81;
                }
              }
            }
          }
          return;
        }
        v22 = 0;
        v13 = v46;
        v7 = v47;
      }
      else
      {
        v22 = 0;
        v7 = v47;
      }
      goto LABEL_61;
    }
    if ( self->_remoteReceiver.session != 0 )
      return;
  }
  v13 = 2;
LABEL_18:
  if ( v8 != 0 )
  {
    if ( v8 == 3 )
    {
      v14 = self->_remoteReceiver.known;
      v15 = 0;
      self->_remoteReceiver.active = 0;
      if ( v4 != 0 && v14 != 0 )
      {
        v16 = self->_remoteReceiver.retired;
        while ( v16[v15] != v4 )
        {
          if ( ++v15 == 8 )
          {
            v17 = self->_remoteReceiver.retiredIndex;
            v16[v17 & 7] = v4;
            self->_remoteReceiver.retiredIndex = v17 + 1;
            break;
          }
        }
      }
      v13 += 4;
    }
  }
  else
  {
    v18 = self->_remoteReceiver.known;
    v19 = 0;
    self->_remoteReceiver.active = 0;
    if ( v4 != 0 && v18 != 0 )
    {
      v20 = self->_remoteReceiver.retired;
      while ( v20[v19] != v4 )
      {
        if ( ++v19 == 8 )
        {
          v21 = self->_remoteReceiver.retiredIndex;
          v20[v21 & 7] = v4;
          self->_remoteReceiver.retiredIndex = v21 + 1;
          break;
        }
      }
    }
    v13 += 8;
  }
  if ( v13 << 31 != 0 )
  {
    v47 = v7;
    goto LABEL_39;
  }
  v22 = 1;
LABEL_61:
  if ( sub_EA54() == 0 && !sub_12128() && sub_E264() == 0 && self->_localDragging == 0 )
  {
    v34 = objc_msgSend([UIApplication class], "sharedApplication");
    if ( [(UIApplication *)v34 statusBarOrientation] == UIInterfaceOrientationPortrait
      && (self->_open == 0 || self->_remoteDragging != 0) )
    {
      v35 = CACurrentMediaTime();
      remoteWatchdog = self->_remoteWatchdog;
      self->_remoteLastPacketAt = v35;
      if ( remoteWatchdog == NULL )
      {
        v37 = [NSTimer timerWithTimeInterval:0.4 target:self selector:@selector(remoteWatchdogTick:) userInfo:nil repeats:YES];
        self->_remoteWatchdog = objc_msgSend(v37, "retain");
        v38 = objc_msgSend([NSRunLoop class], "mainRunLoop");
        objc_msgSend(v38, "addTimer:forMode:", self->_remoteWatchdog, NSRunLoopCommonModes);
      }
      v39 = v6 + v7;
      if ( v22 == 0 )
      {
        _dragStart = [self capturePanelMotion];
        window = self->_window;
        objc_msgSend(window, "setHidden:", 0);
        self->_remoteDragging = 1;
        [self setVisible:v39];
        objc_msgSend(self, "keepAwake");
        objc_msgSend(self, "refreshState");
      }
      [self setVisible:v39];
      objc_msgSend(self, "keepAwakeDuringDrag");
      if ( v13 < 8 )
      {
        if ( v13 >= 4 )
          [self settleFrom:_dragStart velocity:(a3 & (1ULL << 18)) ? -501.0f : ((a3 & (1ULL << 19)) ? 501.0f : 0.0f)];
        return;
      }
      v40 = 1;
LABEL_74:
      objc_msgSend(self, "closeAnimated:", v40);
      return;
    }
  }
  if ( self->_remoteDragging != 0 )
  {
    v40 = 0;
    goto LABEL_74;
  }
  v41 = self->_remoteReceiver.known;
  self->_remoteReceiver.active = 0;
  if ( v41 != 0 )
  {
    session = self->_remoteReceiver.session;
    if ( session != 0 )
    {
      v32 = self->_remoteReceiver.retired;
      v42 = 0;
      while ( v32[v42] != session )
      {
        if ( ++v42 == 8 )
          goto LABEL_80;
      }
    }
  }
}

- (void)settleFrom:(float)start velocity:(float)velocity {
  CGFloat visible = [self visible];
  BOOL shouldOpen = velocity < -500.0f;
  if (velocity >= -500.0f && velocity <= 500.0f) {
    if (start <= _panelHeight * 0.5f)
      shouldOpen = visible > _panelHeight * 0.3f;
    else
      shouldOpen = visible >= _panelHeight * 0.6f;
  }
  if (shouldOpen)
    [self openAnimated:YES];
  else
    [self closeAnimated:YES];
  return;
}

- (void)positionTrackingBegan:(id)a3 {
  self->_scrubbing = 1;
  self->_awaitingSeekConfirmation = 0;
  objc_msgSend(self, "keepAwake");
}

- (void)positionChanged:(id)a3 {
  double v5; 
  float v6; 

  objc_msgSend(self, "keepAwake");
  v5 = cs_coerce_float(objc_msgSend(a3, "value"));
  v6 = cs_coerce_float(objc_msgSend(a3, "maximumValue"));
  objc_msgSend(self, "updatePositionLabelsForValue:duration:", v5, v6);
}

- (void)positionTrackingCancelled:(id)a3 {
  self->_scrubbing = 0;
  self->_awaitingSeekConfirmation = 0;
  objc_msgSend(self, "updatePositionSlider");
}

- (void)positionTrackingEnded:(id)a3 {
  NSString *seekBundleID; 
  double v4; 
  id v5; 
  double v6; 
  uint64_t v7; 
  const char *v8; 
  int *v9; 
  float v10; 
  long long v11; 
  double v12; 
  char v13; 
  int v14; 
  void *v15; 
  void *v16; 
  double pendingSeekTime; 
  float v18; 
  id v19; 
  float v20; 

  objc_msgSend(self, "keepAwake");
  self->_pendingSeekTime = cs_coerce_float(objc_msgSend(a3, "value"));
  self->_pendingSeekStartedAt = CACurrentMediaTime();
  self->_awaitingSeekConfirmation = 1;
  if ( objc_msgSend(self->_seekBundleID, "length") != 0 )
  {
    seekBundleID = self->_seekBundleID;
    v4 = cs_coerce_float(objc_msgSend(a3, "value"));
    if ( objc_msgSend(seekBundleID, "length") != 0 && (cs_hidword(v4) & 0x7FFFFFFFu) < 0x7FF00000 )
    {
      sub_1F0FC();
      v5 = (id)objc_msgSend(seekBundleID, "isEqualToString:", @"com.google.ios.youtube");
      v6 = 0.0;
      if ( v4 > 0.0 )
        v6 = v4;
      v7 = llround(v6 * 100.0);
      if ( cs_hidword(v7) <= -1 )
        v7 = 0x7FFFFFFFFFFFFFFFLL;
      if ( v5 != NULL )
      {
        v8 = "com.controlsix.ios6/media/seek/youtube";
        v9 = &dword_2BEA0;
      }
      else
      {
        if ( !objc_msgSend(seekBundleID, "isEqualToString:", @"com.tele.tele6ram") )
          goto LABEL_28;
        v8 = "com.controlsix.ios6/media/seek/telegacy";
        v9 = &dword_2BEA4;
      }
      v14 = *v9;
      if ( v14 >= 0 )
      {
        notify_set_state(v14, v7);
        notify_post(v8);
      }
    }
  }
  else
  {
    v10 = cs_coerce_float(objc_msgSend(a3, "value"));
    v12 = v10;
    cs_hidword(v11) = cs_lodword(v12);
    cs_lodword(v11) = cs_hidword(v12) & 0x7FFFFFFF;
    v13 = LOBYTE(v12) | BYTE4(v12);
    if ( v11 != 0 )
      v13 = 1;
    if ( ((unsigned char)v13 & ((cs_hidword(v12) & 0x7FFFFFFFu) - 0x100000 > 0x7FDFFFFF || __builtin_signbit(v12))) == 0 )
    {
      v20 = v10;
      v19 = sub_15190();
      if ( cs_responds(v19, "setCurrentTrackTime:") != NULL )
      {
        objc_msgSend(v19, "setCurrentTrackTime:", v20);
      }
      else
      {
        if ( byte_2BF3C != 0
          || ((byte_2BF3C = 1, byte_2BF34 != 1)
            ? (void *)(byte_2BF34 = 1,
                       v15 = dlopen("/System/Library/PrivateFrameworks/MediaRemote.framework/MediaRemote", 5),
                       dword_2BF30 = (int)v15)
            : (v15 = (void *)dword_2BF30),
              v15 == NULL) )
        {
          v16 = (void *)dword_2BF38;
        }
        else
        {
          v16 = dlsym(v15, "MRMediaRemoteSetElapsedTime");
          dword_2BF38 = (int)v16;
        }
        if ( v16 != NULL )
          ((void (__fastcall *)(uint32_t, uint32_t))v16)(cs_lodword(v12), cs_hidword(v12));
      }
    }
  }
LABEL_28:
  self->_scrubbing = 0;
  pendingSeekTime = self->_pendingSeekTime;
  v18 = cs_coerce_float(objc_msgSend(a3, "maximumValue"));
  objc_msgSend(self, "updatePositionLabelsForValue:duration:", pendingSeekTime, v18);
  objc_msgSend(self, "updatePositionSlider");
}

- (void)invalidateMusicShuffleCache {
  id v3; 
  NSString *shuffleCacheBundleID; 
  int v5; 
  int v6; 
  unsigned int shuffleCacheEpoch; 
  CSMusicHelperJob *shuffleHelperJob; 
  unsigned int shuffleIntentSerial; 
  NSString *shuffleRequestBundleID; 
  NSString *v11; 
  NSString *v12; 
  id v13; 
  unsigned int v14; 
  unsigned int v15; 

  v3 = sub_CF98();
  if ( objc_msgSend(v3, "isEqualToString:", @"com.apple.Music") != NULL
    || (unsigned char)objc_msgSend(v3, "isEqualToString:", @"com.apple.mobileipod") != 0 )
  {
    shuffleCacheBundleID = self->_shuffleCacheBundleID;
    if ( v3 != NULL )
    {
      v5 = objc_msgSend(shuffleCacheBundleID, "isEqualToString:", v3);
    }
    else
    {
      if ( shuffleCacheBundleID == NULL )
      {
        v6 = 1;
        goto LABEL_9;
      }
      v5 = objc_msgSend(shuffleCacheBundleID, "isEqualToString:", 0);
    }
    v6 = v5;
    if ( v5 != 0 )
      v6 = 1;
LABEL_9:
    self->_shuffleFingerprintValid = 1;
    self->_shuffleFingerprintMode = sub_1363C();
    shuffleCacheEpoch = self->_shuffleCacheEpoch;
    self->_shuffleCacheValid = 0;
    self->_shuffleCacheEpoch = shuffleCacheEpoch + 1;
    if ( v6 != 0 )
      return;
    goto LABEL_10;
  }
  v12 = self->_shuffleCacheBundleID;
  if ( v12 == NULL )
  {
    self->_shuffleFingerprintValid = 0;
    self->_shuffleFingerprintMode = -1;
    v15 = self->_shuffleCacheEpoch;
    self->_shuffleCacheValid = 0;
    self->_shuffleCacheEpoch = v15 + 1;
    return;
  }
  v3 = NULL;
  v13 = (id)objc_msgSend(v12, "isEqualToString:", 0);
  v14 = self->_shuffleCacheEpoch;
  self->_shuffleFingerprintMode = -1;
  self->_shuffleFingerprintValid = 0;
  self->_shuffleCacheValid = 0;
  self->_shuffleCacheEpoch = v14 + 1;
  if ( v13 == NULL )
  {
LABEL_10:
    shuffleHelperJob = self->_shuffleHelperJob;
    shuffleIntentSerial = self->_shuffleIntentSerial;
    ++self->_shuffleRequestSerial;
    self->_shuffleIntentSerial = shuffleIntentSerial + 1;
    objc_msgSend(shuffleHelperJob, "cancel");
    objc_msgSend(self->_shuffleHelperJob, "release");
    shuffleRequestBundleID = self->_shuffleRequestBundleID;
    self->_shuffleLatestDesired = -1;
    self->_shuffleCachedState = -1;
    self->_shufflePending.desired = -1;
    self->_shuffleWritePending = 0;
    self->_shuffleHelperJob = NULL;
    cs_hidword(self->_shufflePending.deadline) = 0;
    cs_lodword(self->_shufflePending.deadline) = 0;
    self->_shufflePending.active = 0;
    objc_msgSend(shuffleRequestBundleID, "release");
    v11 = self->_shuffleCacheBundleID;
    self->_shuffleRequestBundleID = NULL;
    objc_msgSend(v11, "release");
    self->_shuffleCacheBundleID = (NSString *)objc_msgSend(v3, "copy");
  }
}

- (void)invalidateMusicShuffleCacheIfNeeded {
  id v3; 
  NSString *v4; 
  int v5; 
  int v6; 
  int v7; 
  NSString *shuffleCacheBundleID; 

  v3 = sub_CF98();
  if ( objc_msgSend(v3, "isEqualToString:", @"com.apple.Music") == NULL
    && objc_msgSend(v3, "isEqualToString:", @"com.apple.mobileipod") == NULL )
  {
    shuffleCacheBundleID = self->_shuffleCacheBundleID;
    if ( shuffleCacheBundleID != NULL && !objc_msgSend(shuffleCacheBundleID, "isEqualToString:", 0) )
      goto LABEL_12;
    return;
  }
  v4 = self->_shuffleCacheBundleID;
  if ( v3 != NULL )
  {
    v5 = objc_msgSend(v4, "isEqualToString:", v3);
  }
  else
  {
    if ( v4 == NULL )
    {
      v6 = 1;
      goto LABEL_9;
    }
    v5 = objc_msgSend(v4, "isEqualToString:", 0);
  }
  v6 = v5;
  if ( v5 != 0 )
    v6 = 1;
LABEL_9:
  v7 = sub_1363C();
  if ( v6 == 0 || self->_shuffleFingerprintValid == 0 || self->_shuffleFingerprintMode != v7 )
LABEL_12:
    objc_msgSend(self, "invalidateMusicShuffleCache");
}

- (void)requestMusicShuffleReadForBundle:(NSString *)bundle {
  if (_shuffleHelperJob || _shuffleCacheValid || ![bundle length])
    return;
  unsigned int serial = ++_shuffleRequestSerial;
  unsigned int epoch = _shuffleCacheEpoch;
  _shuffleHelperJob = [sub_13A3E(@"read", ^BOOL {
    return serial == _shuffleRequestSerial && [bundle isEqualToString:(id)sub_CF98()];
  }, ^(BOOL success, int mode) {
    if (serial != _shuffleRequestSerial)
      return;
    [_shuffleHelperJob release];
    _shuffleHelperJob = nil;
    if (![bundle isEqualToString:(id)sub_CF98()]) {
      [self invalidateMusicShuffleCache];
      return;
    }
    _shuffleCachedState = !success ? -1 : (mode == 1 ? 0 : (mode == 2 || mode == 3 ? 1 : -1));
    _shuffleCacheValid = epoch == _shuffleCacheEpoch || !success;
    if (!_window.hidden)
      [self renderShuffleButtonFromCache];
  }) retain];
  if (!_shuffleHelperJob) {
    _shuffleCacheValid = YES;
    _shuffleCachedState = -1;
  }
}

- (void)refreshShuffleButton {
  id v3; 

  v3 = sub_CF98();
  if ( objc_msgSend(v3, "isEqualToString:", @"com.apple.Music") != NULL
    || objc_msgSend(v3, "isEqualToString:", @"com.apple.mobileipod") != NULL )
  {
    if ( !objc_msgSend(self->_shuffleCacheBundleID, "isEqualToString:", v3) )
      objc_msgSend(self, "invalidateMusicShuffleCache");
    objc_msgSend(self, "requestMusicShuffleReadForBundle:", v3);
  }
  else if ( self->_shuffleCacheBundleID != NULL )
  {
    objc_msgSend(self, "invalidateMusicShuffleCache");
  }
  objc_msgSend(self, "renderShuffleButtonFromCache");
}

- (void)renderShuffleButtonFromCache {
  id v3; 
  int v4; 
  int shuffleCachedState; 
  int v6; 
  double v7; 
  double v8; 
  unsigned int shuffleLatestDesired; 
  NSString *shuffleRequestBundleID; 
  float v11; 
  float v12; 
  bool v13; 

  v3 = sub_CF98();
  v4 = objc_msgSend(v3, "isEqualToString:", @"com.apple.Music") != NULL
    || objc_msgSend(v3, "isEqualToString:", @"com.apple.mobileipod") != NULL;
  if ( objc_msgSend(self->_shuffleCacheBundleID, "isEqualToString:", v3) )
    shuffleCachedState = self->_shuffleCachedState;
  else
    shuffleCachedState = -1;
  v6 = v4 && objc_msgSend(self->_shuffleRequestBundleID, "isEqualToString:", v3);
  v7 = CACurrentMediaTime();
  if ( self->_shufflePending.active != 0 )
  {
    v8 = v7;
    cs_lodword(v7) = 0;
    if ( (cs_hidword(v7) & 0x7FFFFFFFu) <= 0x7FEFFFFF && v6 && self->_shufflePending.deadline > v8 )
    {
      shuffleCachedState = self->_shufflePending.desired;
      goto LABEL_16;
    }
    cs_hidword(self->_shufflePending.deadline) = 0;
    cs_lodword(self->_shufflePending.deadline) = 0;
    self->_shufflePending.desired = -1;
    self->_shufflePending.active = 0;
  }
  cs_lodword(v7) = 1;
LABEL_16:
  shuffleLatestDesired = self->_shuffleLatestDesired;
  if ( shuffleLatestDesired >= 2 )
    shuffleLatestDesired = shuffleCachedState;
  if ( self->_shuffleWritePending == 0 )
    shuffleLatestDesired = shuffleCachedState;
  if ( !v6 )
    shuffleLatestDesired = shuffleCachedState;
  if ( cs_lodword(v7) != 0 && self->_shuffleWritePending == 0 )
  {
    shuffleRequestBundleID = self->_shuffleRequestBundleID;
    if ( shuffleRequestBundleID != NULL )
    {
      objc_msgSend(shuffleRequestBundleID, "release");
      self->_shuffleRequestBundleID = NULL;
    }
  }
  if ( v4 )
  {
    v11 = 0.64f;
    v12 = 1.0;
    v13 = shuffleLatestDesired == 1;
  }
  else
  {
    v11 = 1.0;
    v12 = 0.64f;
    v13 = sub_1363C() == 0;
  }
  if ( v13 )
    v11 = v12;
  self->_shuffleButton.alpha = v11;
}

- (BOOL)toggleMusicShuffleIfAvailable {
  id v3; 
  id v4; 
  int shuffleWritePending; 
  int shuffleCachedState; 
  unsigned int shuffleLatestDesired; 
  double v8; 
  double v9; 
  bool v10; 
  int v11; 
  CSMusicHelperJob *shuffleHelperJob; 
  unsigned int v13; 
  unsigned int shuffleCacheEpoch; 
  NSString *shuffleRequestBundleID; 
  CFStringRef v16; 
  CSMusicHelperJob *v17; 
  CSMusicHelperJob *v18; 
  dispatch_time_t v19; 
  unsigned int v21; 
  uint32_t block[7]; 
  uint32_t v23[9]; 
  uint32_t v24[8]; 

  v3 = sub_CF98();
  if ( objc_msgSend(v3, "isEqualToString:", @"com.apple.Music") == NULL
    && objc_msgSend(v3, "isEqualToString:", @"com.apple.mobileipod") == NULL )
  {
    return 0;
  }
  if ( !objc_msgSend(self->_shuffleCacheBundleID, "isEqualToString:", v3) )
    objc_msgSend(self, "invalidateMusicShuffleCache");
  v4 = (id)objc_msgSend(self->_shuffleRequestBundleID, "isEqualToString:", v3);
  shuffleWritePending = (unsigned char)self->_shuffleWritePending;
  shuffleCachedState = self->_shuffleCachedState;
  shuffleLatestDesired = self->_shuffleLatestDesired;
  v8 = CACurrentMediaTime();
  v9 = v8;
  if ( shuffleLatestDesired >= 2 )
    shuffleLatestDesired = shuffleCachedState;
  if ( shuffleWritePending == 0 )
    shuffleLatestDesired = shuffleCachedState;
  if ( v4 == NULL )
    shuffleLatestDesired = shuffleCachedState;
  if ( self->_shufflePending.active != 0 )
  {
    v10 = v4 == NULL;
    if ( v4 != NULL )
      v10 = (cs_hidword(v8) & 0x7FFFFFFFu) >= 0x7FF00000;
    if ( !v10 && self->_shufflePending.deadline > v8 )
      shuffleLatestDesired = self->_shufflePending.desired;
  }
  self->_shufflePending.active = (cs_hidword(v8) & 0x7FFFFFFFu) < 0x7FF00000;
  v11 = shuffleLatestDesired != 1;
  shuffleHelperJob = self->_shuffleHelperJob;
  v13 = self->_shuffleRequestSerial + 1;
  shuffleCacheEpoch = self->_shuffleCacheEpoch;
  v21 = self->_shuffleIntentSerial + 1;
  self->_shuffleIntentSerial = v21;
  self->_shufflePending.desired = v11;
  self->_shuffleRequestSerial = v13;
  self->_shuffleCacheEpoch = shuffleCacheEpoch + 1;
  self->_shufflePending.deadline = v9 + 1.2;
  objc_msgSend(shuffleHelperJob, "cancel");
  objc_msgSend(self->_shuffleHelperJob, "release");
  self->_shuffleLatestDesired = v11;
  self->_shuffleWritePending = 1;
  shuffleRequestBundleID = self->_shuffleRequestBundleID;
  self->_shuffleCacheValid = 0;
  self->_shuffleHelperJob = NULL;
  objc_msgSend(shuffleRequestBundleID, "release");
  self->_shuffleRequestBundleID = (NSString *)objc_msgSend(v3, "copy");
  NSString *bundle = v3;
  unsigned int serial = v13;
  unsigned int epoch = shuffleCacheEpoch + 1;
  v18 = [sub_13A3E(v11 ? @"on" : @"off", ^BOOL {
    return serial == _shuffleRequestSerial && [bundle isEqualToString:(id)sub_CF98()];
  }, ^(BOOL success, int mode) {
    if (serial != _shuffleRequestSerial)
      return;
    [_shuffleHelperJob release];
    _shuffleHelperJob = nil;
    _shuffleWritePending = NO;
    _shuffleLatestDesired = -1;
    if (![bundle isEqualToString:(id)sub_CF98()]) {
      [self invalidateMusicShuffleCache];
      return;
    }
    _shuffleCachedState = !success ? -1 : (mode == 1 ? 0 : (mode == 2 || mode == 3 ? 1 : -1));
    _shuffleCacheValid = epoch == _shuffleCacheEpoch || !success;
    if (!success) {
      _shufflePending.active = NO;
      _shufflePending.desired = -1;
      _shufflePending.deadline = 0.0;
    }
    if (!_window.hidden)
      [self renderShuffleButtonFromCache];
  }) retain];
  self->_shuffleHelperJob = v18;
  if ( v18 == NULL )
  {
    self->_shuffleLatestDesired = -1;
    self->_shuffleWritePending = 0;
    self->_shuffleCachedState = -1;
    self->_shuffleCacheValid = 1;
    cs_hidword(self->_shufflePending.deadline) = 0;
    cs_lodword(self->_shufflePending.deadline) = 0;
    self->_shufflePending.desired = -1;
    self->_shufflePending.active = 0;
  }
  objc_msgSend(self, "refreshShuffleButton");
  dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 1250000000), dispatch_get_main_queue(), ^{
    if (v21 == _shuffleIntentSerial && !_window.hidden)
      [self renderShuffleButtonFromCache];
  });
  return 1;
}

- (void)refreshBackgroundPlaybackIndicator {
  UIButton *v3; 
  UIActivityIndicatorView *v4; 
  UIActivityIndicatorView *v5; 
  UIActivityIndicatorView *v6; 
  UIButton *mediaAppButton; 
  CGFloat MidX; 
  UIButton *v9; 
  CGFloat v10; 
  CGFloat MidY; 
  UIColor *v12; 
  id v13; 
  CGRect v14; 
  CGRect rect; 
  CGRect v16; 

  if ( (self->_backgroundPlaybackTimer != NULL || self->_backgroundPlaybackJob != NULL)
    && self->_open != 0
    && objc_msgSend(self->_window, "isHidden") == NULL
    && (v3 = self->_mediaAppButton) != NULL )
  {
    if ( self->_mediaLoadingIndicator == NULL )
    {
      v4 = objc_msgSend([UIActivityIndicatorView class], "alloc");
      v5 = objc_msgSend(v4, "initWithActivityIndicatorStyle:", 1);
      v6 = objc_msgSend(v5, "autorelease");
      self->_mediaLoadingIndicator = v6;
      objc_msgSend(v6, "setBounds:", 0, 0, 1105199104, 1105199104);
      mediaAppButton = self->_mediaAppButton;
      if ( mediaAppButton != NULL )
      {
        objc_msgSend_stret(&v14, mediaAppButton, "bounds");
        rect = v14;
      }
      else
      {
        rect.size.height = 0.0;
        rect.size.width = 0.0;
        rect.origin.y = 0.0;
        memset(&v14, 0, sizeof(v14));
        rect.origin.x = 0.0;
      }
      MidX = CGRectGetMidX(rect);
      v9 = self->_mediaAppButton;
      v10 = MidX;
      if ( v9 != NULL )
      {
        objc_msgSend_stret(&v14, v9, "bounds");
        v16 = v14;
      }
      else
      {
        v16.size.height = 0.0;
        v16.size.width = 0.0;
        v16.origin.y = 0.0;
        memset(&v14, 0, sizeof(v14));
        v16.origin.x = 0.0;
      }
      MidY = CGRectGetMidY(v16);
      objc_msgSend(self->_mediaLoadingIndicator, "setCenter:", v10, MidY);
      objc_msgSend(self->_mediaLoadingIndicator, "setAutoresizingMask:", 45);
      v12 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 0, 1053609165);
      objc_msgSend(self->_mediaLoadingIndicator, "setBackgroundColor:", v12);
      v13 = objc_msgSend(self->_mediaLoadingIndicator, "layer");
      objc_msgSend(v13, "setCornerRadius:", 1096810496);
      objc_msgSend(self->_mediaLoadingIndicator, "setUserInteractionEnabled:", 0);
      objc_msgSend(self->_mediaLoadingIndicator, "setIsAccessibilityElement:", 0);
      objc_msgSend(self->_mediaLoadingIndicator, "setHidesWhenStopped:", 1);
      objc_msgSend(self->_mediaAppButton, "addSubview:", self->_mediaLoadingIndicator);
      v3 = self->_mediaAppButton;
    }
    objc_msgSend(v3, "setAccessibilityValue:", @"Loading");
    if ( !objc_msgSend(self->_mediaLoadingIndicator, "isAnimating") )
      objc_msgSend(self->_mediaLoadingIndicator, "startAnimating");
  }
  else
  {
    if ( objc_msgSend(self->_mediaLoadingIndicator, "isAnimating") )
      objc_msgSend(self->_mediaLoadingIndicator, "stopAnimating");
    objc_msgSend(self->_mediaAppButton, "setAccessibilityValue:", 0);
  }
}

- (void)cancelBackgroundPlayback {
  NSTimer *backgroundPlaybackTimer; 
  CSMusicHelperJob *backgroundPlaybackJob; 
  NSString *backgroundPlaybackBundle; 

  backgroundPlaybackTimer = self->_backgroundPlaybackTimer;
  ++self->_backgroundPlaybackSerial;
  objc_msgSend(backgroundPlaybackTimer, "invalidate");
  objc_msgSend(self->_backgroundPlaybackTimer, "release");
  backgroundPlaybackJob = self->_backgroundPlaybackJob;
  self->_backgroundPlaybackTimer = NULL;
  objc_msgSend(backgroundPlaybackJob, "cancel");
  objc_msgSend(self->_backgroundPlaybackJob, "release");
  backgroundPlaybackBundle = self->_backgroundPlaybackBundle;
  self->_backgroundPlaybackJob = NULL;
  objc_msgSend(backgroundPlaybackBundle, "release");
  self->_backgroundPlaybackBundle = NULL;
  objc_msgSend(self, "refreshBackgroundPlaybackIndicator");
}

- (BOOL)backgroundPlaybackHasAudio {
  id v3; 
  id v4; 

  if ( sub_10E78() != 0 )
    return 1;
  v3 = sub_10ECA();
  v4 = objc_msgSend(v3, "objectForKey:", @"playing");
  return (unsigned char)objc_msgSend(v4, "boolValue");
}

- (BOOL)backgroundPlaybackSourceChanged {
  id v3; 

  v3 = sub_146EE();
  return objc_msgSend(v3, "length") == NULL
      || objc_msgSend(v3, "isEqualToString:", self->_backgroundPlaybackBundle) == NULL;
}

- (void)backgroundPlaybackStateChanged {
  CSMusicHelperJob *backgroundPlaybackJob; 

  if ( (self->_backgroundPlaybackTimer != NULL || self->_backgroundPlaybackJob != NULL)
    && (objc_msgSend(self, "backgroundPlaybackHasAudio") != 0
     || objc_msgSend(self, "backgroundPlaybackSourceChanged") != 0) )
  {
    backgroundPlaybackJob = self->_backgroundPlaybackJob;
    if ( backgroundPlaybackJob == NULL
      || objc_msgSend(backgroundPlaybackJob, "cancelBeforeCommit") != 0 )
    {
      objc_msgSend(self, "cancelBackgroundPlayback");
    }
  }
}

- (void)backgroundPlaybackDeadline:(id)a3 {
  long long v3; 
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  long long v8; 
  long long v9; 
  long long v10; 
  double v11; 
  int v12; 
  double v13; 
  NSTimer *v14; 
  NSRunLoop *v15; 
  int v16; 
  CSMusicHelperJob *v17; 
  CSMusicHelperJob *v18; 
  unsigned int v19; 
  int v20; 
  uint32_t v21[7]; 
  uint32_t v22[7]; 
  id v23; 
  long long v24; 
  long long v25; 
  long long v26; 
  long long v27; 
  long long v28; 
  long long v29; 
  long long v30; 
  long long v31; 

  v24 = v3;
  v25 = v4;
  v26 = v5;
  v27 = v6;
  v28 = v7;
  v29 = v8;
  v30 = v9;
  v31 = v10;
  v23 = self;
  if ( self->_backgroundPlaybackTimer != a3 )
    return;
  v11 = CACurrentMediaTime() - *((double *)v23 + 25);
  if ( v11 > 10.0 )
    goto LABEL_14;
  v19 = (unsigned int)objc_msgSend(v23, "backgroundPlaybackSourceChanged");
  if ( ((unsigned int)objc_msgSend(v23, "backgroundPlaybackHasAudio") | v19) != 0
    || (((cs_lodword(v11) | cs_hidword(v11) & 0x7FFFFFFF) == 0)
      | !__CFSUB__((unsigned long long)(*(uint64_t *)&v11 - 1LL) >> 32, 0xFFFFF, cs_lodword(v11) == 0)
      | ((cs_hidword(v11) & 0x7FFFFFFFu) - 0x100000 < 0x7FE00000 && cs_hidword(v11) > -1)) != 1 )
  {
    v12 = 1;
  }
  else
  {
    v12 = 2 * (v11 >= 4.0);
  }
  v20 = v12;
  objc_msgSend(*((id *)v23 + 46), "invalidate");
  objc_msgSend(*((id *)v23 + 46), "release");
  *((uint32_t *)v23 + 46) = 0;
  if ( v20 != 2 )
  {
    if ( v20 == 0 )
    {
      v13 = 0.01;
      if ( 4.0 - v11 > 0.01 )
        v13 = 4.0 - v11;
      v14 = objc_msgSend([NSTimer class], "timerWithTimeInterval:target:selector:userInfo:repeats:", v13, v23, "backgroundPlaybackDeadline:", 0, 0);
      *((id *)v23 + 46) = objc_msgSend(v14, "retain");
      v15 = objc_msgSend([NSRunLoop class], "mainRunLoop");
      objc_msgSend(v15, "addTimer:forMode:", *((uint32_t *)v23 + 46), NSRunLoopCommonModes);
      return;
    }
LABEL_14:
    objc_msgSend(v23, "cancelBackgroundPlayback");
    return;
  }
  v22[2] = 0;
  v22[3] = sub_14C80;
  v22[4] = &dword_283C0;
  v21[4] = &dword_283D8;
  v21[1] = -1040187392;
  v21[2] = 0;
  v16 = *((uint32_t *)v23 + 49);
  v22[5] = v23;
  v22[1] = -1040187392;
  v21[3] = sub_14D12;
  v22[0] = _NSConcreteStackBlock;
  v22[6] = v16;
  v21[5] = v23;
  v21[6] = v16;
  v21[0] = _NSConcreteStackBlock;
  v17 = sub_13A3E(@"play", (BOOL (^)(void))v22, (void (^)(BOOL, int))v21);
  v18 = objc_msgSend(v17, "retain");
  *((uint32_t *)v23 + 47) = v18;
  if ( v18 == NULL )
    objc_msgSend(v23, "cancelBackgroundPlayback");
}

- (void)armBackgroundPlaybackForBundle:(id)a3 {
  NSTimer *v5; 
  NSRunLoop *v6; 
  unsigned int backgroundPlaybackSerial; 
  dispatch_time_t v8; 
  uint32_t block[7]; 

  objc_msgSend(self, "cancelBackgroundPlayback");
  if ( objc_msgSend(a3, "length") != NULL
    && objc_msgSend(a3, "isEqualToString:", @"com.apple.mobileipod") == NULL
    && objc_msgSend(a3, "isEqualToString:", @"com.apple.Music") == NULL )
  {
    self->_backgroundPlaybackBundle = (NSString *)objc_msgSend(a3, "copy");
    self->_backgroundPlaybackStartedAt = CACurrentMediaTime();
    v5 = objc_msgSend([NSTimer class], "timerWithTimeInterval:target:selector:userInfo:repeats:", 4.0, self, "backgroundPlaybackDeadline:", 0, 0);
    self->_backgroundPlaybackTimer = objc_msgSend(v5, "retain");
    v6 = objc_msgSend([NSRunLoop class], "mainRunLoop");
    objc_msgSend(v6, "addTimer:forMode:", self->_backgroundPlaybackTimer, NSRunLoopCommonModes);
    objc_msgSend(self, "refreshBackgroundPlaybackIndicator");
    notify_post("com.controlsix.ios6/media/request-status");
    backgroundPlaybackSerial = self->_backgroundPlaybackSerial;
    v8 = dispatch_time(0, 3800000000LL);
    block[4] = &stru_282E8;
    block[5] = self;
    block[0] = _NSConcreteStackBlock;
    block[1] = -1040187392;
    block[6] = backgroundPlaybackSerial;
    block[2] = 0;
    block[3] = sub_14F18;
    dispatch_after(v8, &_dispatch_main_q, (dispatch_block_t)block);
  }
}

- (void)shufflePressed:(id)a3 {
  long long v3; 
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  long long v8; 
  long long v9; 
  long long v10; 
  dispatch_time_t v11; 
  void (__fastcall *v12)(id, SEL, bool); 
  void (__fastcall *v13)(id, SEL, bool); 
  int v14; 
  SEL v15; 
  SEL v16; 
  SEL v17; 
  id v18; 
  uint32_t block[6]; 
  id v20; 
  long long v21; 
  long long v22; 
  long long v23; 
  long long v24; 
  long long v25; 
  long long v26; 
  long long v27; 
  long long v28; 

  v21 = v3;
  v22 = v4;
  v23 = v5;
  v24 = v6;
  v25 = v7;
  v26 = v8;
  v27 = v9;
  v28 = v10;
  v20 = self;
  objc_msgSend(self, "keepAwake");
  if ( objc_msgSend(v20, "toggleMusicShuffleIfAvailable") == NULL )
  {
    v18 = sub_15190();
    v16 = @selector(toggleShuffle);
    if ( objc_msgSend(v18, "respondsToSelector:", v16) != NULL )
    {
      objc_msgSend(v18, "performSelector:", v16);
    }
    else
    {
      v14 = sub_1363C();
      v17 = @selector(setShuffleMode:);
      v15 = @selector(setShuffleEnabled:);
      if ( objc_msgSend(v18, "respondsToSelector:", v17) != NULL )
      {
        v12 = (void (__fastcall *)(id, SEL, bool))objc_msgSend(v18, "methodForSelector:", v17);
        if ( v12 != NULL )
          v12(v18, v17, v14 == 0);
      }
      else if ( objc_msgSend(v18, "respondsToSelector:", v15) != NULL )
      {
        v13 = (void (__fastcall *)(id, SEL, bool))objc_msgSend(v18, "methodForSelector:", v15);
        if ( v13 != NULL )
          v13(v18, v15, v14 == 0);
      }
    }
    v11 = dispatch_time(0, 120000000);
    block[4] = &dword_28300;
    block[2] = 0;
    block[3] = sub_151E4;
    block[0] = _NSConcreteStackBlock;
    block[1] = -1040187392;
    block[5] = v20;
    dispatch_after(v11, &_dispatch_main_q, (dispatch_block_t)block);
  }
}

- (void)mediaPressed:(id)a3 {
  long long v3; 
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  long long v8; 
  long long v9; 
  long long v10; 
  int v12; 
  unsigned char v13; 
  id v14; 
  id v15; 
  id v16; 
  void (__fastcall *v17)(id, const char *, int); 
  id v18; 
  int v19; 
  dispatch_time_t v20; 
  void (__fastcall *v21)(id, const char *, int); 
  id v22; 
  uint32_t block[6]; 
  id v24; 
  long long v25; 
  long long v26; 
  long long v27; 
  long long v28; 
  long long v29; 
  long long v30; 
  long long v31; 
  long long v32; 

  v25 = v3;
  v26 = v4;
  v27 = v5;
  v28 = v6;
  v29 = v7;
  v30 = v8;
  v31 = v9;
  v32 = v10;
  v24 = self;
  objc_msgSend(self, "keepAwake");
  v12 = *((uint32_t *)v24 + 46) != 0 || *((uint32_t *)v24 + 47) != 0;
  objc_msgSend(v24, "cancelBackgroundPlayback");
  v13 = sub_10E78();
  v14 = sub_10ECA();
  if ( v14 != NULL )
  {
    v15 = objc_msgSend(v14, "objectForKey:", @"playing");
    v13 = (unsigned char)objc_msgSend(v15, "boolValue");
  }
  if ( (((unsigned int)objc_msgSend(a3, "tag") ^ 1 | v13) != 0 || v12) << 31 == 0 )
  {
    v16 = sub_146EE();
    objc_msgSend(v24, "armBackgroundPlaybackForBundle:", v16);
  }
  v22 = sub_15190();
  if ( objc_msgSend(a3, "tag") == 1 )
  {
    if ( cs_responds(v22, "togglePlayPause") != NULL )
      objc_msgSend(v22, "performSelector:", @selector(togglePlayPause));
  }
  else if ( cs_responds(v22, "changeTrack:") != NULL )
  {
    v17 = (void (__fastcall *)(id, const char *, int))objc_msgSend(v22, "methodForSelector:", "changeTrack:");
    if ( v17 != NULL )
    {
      v21 = v17;
      v18 = objc_msgSend(a3, "tag");
      v19 = 1;
      if ( v18 == NULL )
        v19 = -1;
      v21(v22, "changeTrack:", v19);
    }
  }
  v20 = dispatch_time(0, 120000000);
  block[4] = &dword_28300;
  block[0] = _NSConcreteStackBlock;
  block[1] = -1040187392;
  block[2] = 0;
  block[3] = sub_15490;
  block[5] = v24;
  dispatch_after(v20, &_dispatch_main_q, (dispatch_block_t)block);
}

- (void)toggleSwitch:(id)a3 {
  long long v3; 
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  long long v8; 
  long long v9; 
  long long v10; 
  id AssociatedObject; 
  CFStringRef v13; 
  CFStringRef v14; 
  id v15; 
  CFPropertyListRef *v16; 
  id v17; 
  const char *v18; 
  uint32_t v19; 
  UIAlertView *v20; 
  UIAlertView *v21; 
  UIAlertView *v22; 
  dispatch_time_t v23; 
  uint32_t *v24; 
  Class Class; 
  id v26; 
  uint32_t block[6]; 
  uint32_t v28[6]; 
  id v29; 
  long long v30; 
  long long v31; 
  long long v32; 
  long long v33; 
  long long v34; 
  long long v35; 
  long long v36; 
  long long v37; 

  v30 = v3;
  v31 = v4;
  v32 = v5;
  v33 = v6;
  v34 = v7;
  v35 = v8;
  v36 = v9;
  v37 = v10;
  v29 = self;
  objc_msgSend(self, "keepAwake");
  AssociatedObject = objc_getAssociatedObject(a3, &byte_2BED8);
  if ( AssociatedObject != NULL )
  {
    if ( objc_msgSend(AssociatedObject, "isEqualToString:", @"com.controlsix.telegacy-notifications") != NULL )
    {
      v13 = sub_C80C();
      if ( v13 == NULL )
        goto LABEL_10;
      v14 = v13;
      v15 = sub_1E6B6(v13);
      v16 = (CFPropertyListRef *)&kCFBooleanFalse;
      if ( v15 == NULL )
        v16 = (CFPropertyListRef *)&kCFBooleanTrue;
      CFPreferencesSetValue(@"enabled", *v16, v14, kCFPreferencesCurrentUser, kCFPreferencesAnyHost);
      if ( CFPreferencesSynchronize(v14, kCFPreferencesCurrentUser, kCFPreferencesAnyHost) != 0
        && sub_1E6B6(v14) == (id)(v15 == NULL) )
      {
        v17 = objc_msgSend(v14, "stringByAppendingString:", @"/preferences.changed");
        v18 = (const char *)objc_msgSend(v17, "UTF8String");
        v19 = notify_post(v18);
        objc_msgSend(v29, "refreshSwitchButtons");
        if ( v19 == 0 )
          return;
      }
      else
      {
LABEL_10:
        objc_msgSend(v29, "refreshSwitchButtons");
      }
      objc_msgSend(v29, "closeAnimated:", 0);
      v20 = objc_msgSend([UIAlertView class], "alloc");
      v21 = objc_msgSend(v20, "initWithTitle:message:delegate:cancelButtonTitle:otherButtonTitles:", @"Telegacy Notifications", @"Could not change notifications. Check that the notification helper is installed.", 0, @"OK", 0);
      v22 = objc_msgSend(v21, "autorelease");
      objc_msgSend(v22, "show");
      return;
    }
    if ( objc_msgSend(AssociatedObject, "isEqualToString:", @"com.controlsix.ssh") != NULL )
    {
      sub_15844("toggle");
      v23 = dispatch_time(0, 180000000);
      v28[2] = 0;
      v28[3] = sub_158EC;
      v28[4] = &dword_28300;
      v28[0] = _NSConcreteStackBlock;
      v28[1] = -1040187392;
      v24 = v28;
      v28[5] = v29;
    }
    else
    {
      Class = objc_getClass("FSSwitchPanel");
      if ( Class == NULL )
        return;
      v26 = objc_msgSend(Class, "sharedPanel");
      objc_msgSend(v26, "applyActionForSwitchIdentifier:", AssociatedObject);
      v23 = dispatch_time(0, 150000000);
      block[4] = &dword_28300;
      block[0] = _NSConcreteStackBlock;
      block[1] = -1040187392;
      v24 = block;
      block[2] = 0;
      block[3] = sub_158FE;
      block[5] = v29;
    }
    dispatch_after(v23, &_dispatch_main_q, (dispatch_block_t)v24);
  }
}

- (void)screenRecordingPressed:(id)sender {
  if (!cs_recorder_available()) {
    [self refreshScreenRecordingButton];
    return;
  }
  [self keepAwake];
  [self closeAnimated:YES];
  dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 260000000), dispatch_get_main_queue(), ^{
    if (!cs_recorder_available())
      return;
    int result = cs_send_recorder_menu();
    if (result)
      NSLog(@"ControlSix: recorder menu command failed (%d)", result);
  });
  return;
}

- (void)voiceRecordingPressed:(id)a3 {
  int v4; 
  dispatch_queue_t global_queue; 
  dispatch_time_t v6; 
  dispatch_time_t v7; 
  uint32_t v8[6]; 
  uint32_t v9[6]; 
  uint32_t block[6]; 
  posix_spawn_file_actions_t v11; 
  pid_t v12; 
  char *__argv[] = {"/usr/libexec/controlsix-voice", "start", NULL}; 

  objc_msgSend(self, "keepAwake");
  if ( self->_voiceRecordingBusy == 0 )
  {
    self->_voiceRecordingBusy = 1;
    if ( sub_103D0(81) == 49 )
    {
      sub_103D0(83);
    }
    else
    {
      v12 = 0;
      posix_spawn_file_actions_init(&v11);
      posix_spawn_file_actions_addopen(&v11, 1, "/dev/null", 1, 0);
      posix_spawn_file_actions_addopen(&v11, 2, "/dev/null", 1, 0);
      v4 = posix_spawn(&v12, "/usr/libexec/controlsix-voice", &v11, NULL, __argv, environ);
      posix_spawn_file_actions_destroy(&v11);
      if ( v4 == 0 )
      {
        global_queue = dispatch_get_global_queue(-2, 0);
        block[4] = &dword_28574;
        block[5] = v12;
        block[2] = 0;
        block[3] = sub_1FC80;
        block[0] = _NSConcreteStackBlock;
        block[1] = -1073741824;
        dispatch_async(global_queue, (dispatch_block_t)block);
      }
    }
    v6 = dispatch_time(0, 400000000);
    v9[2] = 0;
    v9[3] = sub_15C58;
    v9[4] = &dword_28300;
    v9[5] = self;
    v9[0] = _NSConcreteStackBlock;
    v9[1] = -1040187392;
    dispatch_after(v6, &_dispatch_main_q, (dispatch_block_t)v9);
    v7 = dispatch_time(0, 1000000000);
    v8[5] = self;
    v8[3] = sub_15C72;
    v8[4] = &dword_28300;
    v8[0] = _NSConcreteStackBlock;
    v8[1] = -1040187392;
    v8[2] = 0;
    dispatch_after(v7, &_dispatch_main_q, (dispatch_block_t)v8);
  }
}

- (void)utilityPressed:(id)a3 {
  UIAlertView *v5; 
  UIAlertView *v6; 
  UIAlertView *v7; 
  CSPanelWindow *v8; 
  CSPanelWindow *v9; 
  CSPanelWindow *window; 
  float v11; 
  uint32_t block[7]; 

  objc_msgSend(self, "keepAwake");
  if ( objc_msgSend(a3, "tag") == 0 )
  {
    v5 = objc_msgSend([UIAlertView class], "alloc");
    v6 = objc_msgSend(v5, "initWithTitle:message:delegate:cancelButtonTitle:otherButtonTitles:", @"ControlSix", @"Close all applications?", self, @"Cancel", @"Close", 0);
    v7 = objc_msgSend(v6, "autorelease");
    objc_msgSend(v7, "setTag:", 615);
    objc_msgSend(v7, "show");
    v8 = (CSPanelWindow *)objc_msgSend(v7, "window");
    if ( v8 != NULL )
    {
      v9 = v8;
      window = self->_window;
      if ( v9 != window )
      {
        v11 = cs_coerce_float(objc_msgSend(window, "windowLevel"));
        objc_msgSend(v9, "setWindowLevel:", (float)(v11 + 1.0));
      }
    }
    block[2] = 0;
    block[3] = sub_15E1A;
    block[0] = _NSConcreteStackBlock;
    block[1] = -1040187392;
    block[6] = self;
    block[4] = &dword_28414;
    block[5] = v7;
    dispatch_async(&_dispatch_main_q, (dispatch_block_t)block);
  }
  else if ( objc_msgSend(a3, "tag") == 1 )
  {
    objc_msgSend(self, "closeAllFromAppDrawer");
  }
}

- (void)alertView:(id)a3 clickedButtonAtIndex:(int)a4 {
  id v6; 
  id v7; 
  int v8; 
  int v9; 
  int v10; 
  id v11; 
  MPMediaItem *v12; 
  long long v13; 
  unsigned int v14; 
  long long v15; 
  long long v16; 
  char *v17; 
  NSDate *v18; 
  id v19; 
  int v20; 
  NSNumber *v21; 
  NSDictionary *v22; 
  NSFileManager *v23; 
  dispatch_time_t v24; 
  void *v25; 
  int v26; 
  int v27; 
  void *v28; 
  void *v29; 
  int v30; 
  int v31; 
  int v32; 
  int v33; 
  id v34; 
  NSNumber *v35; 
  id v36; 
  MPMusicPlayerController *v37; 
  NSNumber *v38; 

  if ( objc_msgSend(a3, "tag") == 0 )
  {
    self->_extraDimPromptVisible = 0;
    self->_extraDimAlert = NULL;
    if ( objc_msgSend(a3, "cancelButtonIndex") == (id)a4 || !sub_69CC() )
    {
      self->_extraDimEnabled = 0;
      CFPreferencesSetAppValue(@"ExtraDimEnabled", kCFBooleanFalse, @"com.controlsix.ios6");
      CFPreferencesAppSynchronize(@"com.controlsix.ios6");
      objc_msgSend(self, "setExtraDimmingVisible:", 0);
    }
    else
    {
      self->_extraDimEnabled = 1;
      CFPreferencesSetAppValue(@"ExtraDimEnabled", kCFBooleanTrue, @"com.controlsix.ios6");
      CFPreferencesAppSynchronize(@"com.controlsix.ios6");
      objc_msgSend(self, "scheduleNextExtraDimBoundary");
      v6 = objc_msgSend(self->_brightness, "minimumValue");
      objc_msgSend(self->_brightness, "setValue:", v6);
      v7 = objc_msgSend(self, "beginBrightnessTransaction");
      sub_1644C((int)v7, v8, v9, v10, v25, v26, v27, v28, v29, v30, v31, v32, v33, (int)v34);
      objc_msgSend(self, "endBrightnessTransaction");
      objc_msgSend(self, "reapplyExtraDimmingIfNeeded");
    }
  }
  else if ( objc_msgSend(a3, "tag") == (void*)3 && objc_msgSend(a3, "cancelButtonIndex") != (id)a4 )
  {
    v11 = sub_CF98();
    if ( objc_msgSend(v11, "isEqualToString:", @"com.apple.mobileipod") == NULL )
      goto LABEL_20;
    v37 = objc_msgSend([MPMusicPlayerController class], "iPodMusicPlayer");
    v12 = objc_msgSend(v37, "nowPlayingItem");
    v36 = sub_6620(v12);
    if ( v36 == NULL )
      goto LABEL_20;
    cs_lodword(v13) = objc_msgSend(v37, "currentPlaybackTime");
    LOWORD(v14) = 0;
    v15 = v13;
    v16 = 0;
    if ( v13 < 0 )
      v15 = 0;
    HIWORD(v14) = 32736;
    if ( (cs_hidword(v13) & 0x7FFFFFFFu) - 0x100000 < v14 )
      v16 = v15;
    if ( !__CFSUB__((unsigned long long)(v13 - 1) >> 32, 0xFFFFF, (uint32_t)v13 == 0) )
      v16 = v13;
    if ( ((unsigned int)v13 | cs_hidword(v13) & 0x7FFFFFFF) == 0 )
      v16 = v13;
    v35 = objc_msgSend([NSNumber class], "numberWithDouble:", v16);
    v17 = objc_msgSend(v37, "playbackState");
    v38 = objc_msgSend([NSNumber class], "numberWithBool:", v17 == (uint8_t *)1);
    v18 = objc_msgSend([NSDate class], "date");
    v19 = objc_msgSend(v18, "timeIntervalSince1970");
    v21 = objc_msgSend([NSNumber class], "numberWithDouble:", v19, v20);
    v22 = objc_msgSend([NSDictionary class], "dictionaryWithObjectsAndKeys:", v36, @"persistentID", v35, @"elapsed", v38, @"playing", v21, @"created", 0);
    if ( !objc_msgSend(v22, "writeToFile:atomically:", @"/var/mobile/Library/Preferences/com.controlsix.ios6.respring-media.plist", 1) )
    {
LABEL_20:
      v23 = objc_msgSend([NSFileManager class], "defaultManager");
      objc_msgSend(v23, "removeItemAtPath:error:", @"/var/mobile/Library/Preferences/com.controlsix.ios6.respring-media.plist", 0);
    }
    objc_msgSend(self, "closeAnimated:", 0);
    v24 = dispatch_time(0, 120000000);
    dispatch_after(v24, &_dispatch_main_q, (dispatch_block_t)&stru_2842C);
  }
}

- (void)openSwitchSettings:(id)a3 {
  id v5; 
  id v6; 
  id AssociatedObject; 
  id v8; 
  NSURL *v9; 
  UIApplication *v10; 
  NSURL *v11; 
  Class Class; 
  NSURL *v13; 
  UIApplication *v14; 
  id v15; 

  if ( objc_msgSend(a3, "state") == 1 )
  {
    v5 = objc_msgSend(a3, "view");
    v6 = objc_msgSend([UIButton class], "class");
    if ( objc_msgSend(v5, "isKindOfClass:", v6) != NULL )
    {
      AssociatedObject = objc_getAssociatedObject(v5, &word_2BEDA);
      v8 = objc_getAssociatedObject(v5, &byte_2BED8);
      if ( objc_msgSend(AssociatedObject, "length") != NULL )
      {
        v9 = objc_msgSend([NSURL class], "URLWithString:", AssociatedObject);
        if ( v9 != NULL )
        {
          v13 = v9;
          objc_msgSend(self, "closeAnimated:", 0);
          v10 = objc_msgSend([UIApplication class], "sharedApplication");
          v11 = v13;
          v14 = v10;
          if ( !objc_msgSend(v10, "openURL:", v11) )
            objc_msgSend(v14, "launchApplicationWithIdentifier:suspended:", @"com.apple.Preferences", 0);
        }
      }
      else if ( objc_msgSend(v8, "length") != NULL
             && objc_msgSend(v8, "isEqualToString:", @"com.controlsix.ssh") == NULL )
      {
        Class = objc_getClass("FSSwitchPanel");
        if ( Class != NULL )
        {
          v15 = objc_msgSend(Class, "sharedPanel");
          if ( cs_responds(v15, "hasAlternateActionForSwitchIdentifier:") != NULL
            && objc_msgSend(v15, "hasAlternateActionForSwitchIdentifier:", v8) != NULL )
          {
            objc_msgSend(self, "closeAnimated:", 0);
            objc_msgSend(v15, "applyAlternateActionForSwitchIdentifier:", v8);
          }
        }
      }
    }
  }
}

- (void)releaseTorchDevice {
  id torchDevice; 

  torchDevice = self->_torchDevice;
  if ( torchDevice != NULL )
  {
    if ( objc_msgSend(torchDevice, "respondsToSelector:", @selector(setFlashlightLevel:withError:)) != NULL )
      objc_msgSend(self->_torchDevice, "removeObserver:forKeyPath:", self, @"available");
    objc_msgSend(self->_torchDevice, "release");
    self->_torchDevice = NULL;
  }
}

- (BOOL)turnOnFlashlightHardware {
  long long v2; 
  long long v3; 
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  long long v8; 
  long long v9; 
  NSBundle *v10; 
  Class Class; 
  id v12; 
  id v13; 
  int v14; 
  id v15; 
  id v16; 
  void *v17; 
  id v18; 
  int v20; 
  id v21; 
  id v22; 
  long long v23; 
  long long v24; 
  long long v25; 
  long long v26; 
  long long v27; 
  long long v28; 
  long long v29; 
  long long v30; 

  v23 = v2;
  v24 = v3;
  v25 = v4;
  v26 = v5;
  v27 = v6;
  v28 = v7;
  v29 = v8;
  v30 = v9;
  v21 = self;
  v10 = objc_msgSend([NSBundle class], "bundleWithPath:", @"/System/Library/Frameworks/AVFoundation.framework");
  if ( objc_getClass("AVFlashlight") == NULL && objc_getClass("AVCaptureDevice") == NULL )
    objc_msgSend(v10, "load");
  if ( objc_msgSend(*((id *)v21 + 84), "respondsToSelector:", @selector(setFlashlightLevel:withError:)) != NULL )
  {
    v20 = 0;
    if ( objc_msgSend(*((id *)v21 + 84), "setFlashlightLevel:withError:", 1065353216, &v20) != NULL )
      goto LABEL_10;
  }
  Class = objc_getClass("AVFlashlight");
  if ( Class != NULL )
  {
    v12 = Class;
    if ( objc_msgSend(Class, "instancesRespondToSelector:", "setFlashlightLevel:withError:") != NULL )
    {
      v13 = objc_msgSend(v12, "alloc");
      v22 = objc_msgSend(v13, "init");
      v20 = 0;
      if ( objc_msgSend(v22, "setFlashlightLevel:withError:", 1065353216, &v20) != NULL )
      {
        objc_msgSend(v22, "addObserver:forKeyPath:options:context:", v21, @"available", 0, 0);
        objc_msgSend(v21, "releaseTorchDevice");
        *((uint32_t *)v21 + 84) = v22;
LABEL_10:
        LOBYTE(v14) = 1;
        return v14;
      }
      objc_msgSend(v22, "release");
    }
  }
  v15 = objc_getClass("AVCaptureDevice");
  v16 = objc_msgSend(v15, "defaultDeviceWithMediaType:", @"vide");
  if ( v16 != NULL )
  {
    v17 = v16;
    if ( objc_msgSend(v16, "hasTorch") != NULL )
    {
      LOBYTE(v14) = 0;
      if ( objc_msgSend(v17, "isTorchAvailable") == NULL )
        return v14;
      v20 = 0;
      if ( objc_msgSend(v17, "lockForConfiguration:", &v20) == NULL )
        return v14;
      if ( objc_msgSend(v17, "respondsToSelector:", @selector(setTorchModeOnWithLevel:error:)) != NULL )
      {
        v14 = (int)objc_msgSend(v17, "setTorchModeOnWithLevel:error:", 1065353216, &v20);
      }
      else
      {
        v14 = 1;
        objc_msgSend(v17, "setTorchMode:", 1);
        if ( objc_msgSend(v17, "respondsToSelector:", @selector(isTorchActive)) != NULL )
          v14 = objc_msgSend(v17, "isTorchActive") != NULL;
      }
      objc_msgSend(v17, "unlockForConfiguration");
      if ( v14 != 0 )
      {
        if ( v17 != *((void **)v21 + 84) )
        {
          objc_msgSend(v21, "releaseTorchDevice");
          v18 = objc_msgSend(v17, "retain");
          *((uint32_t *)v21 + 84) = v18;
        }
        return v14;
      }
    }
  }
  LOBYTE(v14) = 0;
  return v14;
}

- (void)turnOffFlashlightHardware {
  id torchDevice; 
  id v4; 
  int v5; 
  int v6; 

  if ( objc_msgSend(self->_torchDevice, "respondsToSelector:", @selector(setFlashlightLevel:withError:)) != NULL )
  {
    torchDevice = self->_torchDevice;
    v6 = 0;
    objc_msgSend(torchDevice, "setFlashlightLevel:withError:", 0, &v6);
    if ( objc_msgSend(self->_torchDevice, "respondsToSelector:", @selector(turnPowerOff)) != NULL )
      objc_msgSend(self->_torchDevice, "turnPowerOff");
  }
  else if ( objc_msgSend(self->_torchDevice, "respondsToSelector:", @selector(lockForConfiguration:)) != NULL )
  {
    v4 = self->_torchDevice;
    v5 = 0;
    if ( objc_msgSend(v4, "lockForConfiguration:", &v5) != NULL )
    {
      objc_msgSend(self->_torchDevice, "setTorchMode:", 0);
      objc_msgSend(self->_torchDevice, "unlockForConfiguration");
    }
  }
  objc_msgSend(self, "releaseTorchDevice");
  self->_fallbackTorchOn = 0;
}

- (void)reassertRequestedFlashlight {
  id v2; 

  if ( self->_torchRequestedOn != 0 )
  {
    if ( sub_1714C(&self->_torchSleepAssertion) != 0 )
    {
      v2 = (id)objc_msgSend(self, "turnOnFlashlightHardware");
      self->_fallbackTorchOn = v2 != NULL;
      if ( v2 != NULL )
        return;
    }
    else
    {
      self->_fallbackTorchOn = 0;
    }
    objc_msgSend(self, "stopRequestedFlashlight");
    objc_msgSend(self, "refreshSwitchButtons");
  }
}

- (void)scheduleFlashlightRecovery {
  if ( self->_torchRequestedOn != 0 )
  {
    objc_msgSend([NSObject class], "cancelPreviousPerformRequestsWithTarget:selector:object:", self, "reassertRequestedFlashlight", 0);
    objc_msgSend(self, "performSelector:withObject:afterDelay:", "reassertRequestedFlashlight", 0, 0.25);
    objc_msgSend(self, "performSelector:withObject:afterDelay:", "reassertRequestedFlashlight", 0, 858993459, 1072902963);
  }
}

- (void)scheduleFlashlightKeepAliveForSerial:(unsigned int)a3 {
  dispatch_time_t v5; 
  uint32_t v6[7]; 

  v5 = dispatch_time(0, 15000000000LL);
  v6[4] = &stru_282E8;
  v6[5] = self;
  v6[2] = 0;
  v6[3] = sub_172EC;
  v6[0] = _NSConcreteStackBlock;
  v6[1] = -1040187392;
  v6[6] = a3;
  dispatch_after(v5, &_dispatch_main_q, (dispatch_block_t)v6);
}

- (void)observeValueForKeyPath:(id)a3 ofObject:(id)a4 change:(id)a5 context:(void *)a6 {
  uint32_t block[6]; 

  if ( self->_torchDevice == a4 && objc_msgSend(a3, "isEqualToString:", @"available") != NULL )
  {
    block[3] = sub_173EA;
    block[4] = &dword_28300;
    block[5] = self;
    block[2] = 0;
    block[0] = _NSConcreteStackBlock;
    block[1] = -1040187392;
    dispatch_async(&_dispatch_main_q, (dispatch_block_t)block);
  }
  else
  {
    [super observeValueForKeyPath:a3 ofObject:a4 change:a5 context:a6];
  }
}

- (void)stopRequestedFlashlight {
  unsigned int torchSleepAssertion; 
  void *v3; 
  void (__fastcall *v5)(unsigned int); 

  self->_torchRequestedOn = 0;
  ++self->_torchRequestSerial;
  objc_msgSend([NSObject class], "cancelPreviousPerformRequestsWithTarget:selector:object:", self, "reassertRequestedFlashlight", 0);
  objc_msgSend(self, "turnOffFlashlightHardware");
  self->_fallbackTorchOn = 0;
  if ( self->_torchSleepAssertion != 0 )
  {
    if ( dword_2BF50 != -1 )
      sub_21744();
    v5 = (void (__fastcall *)(unsigned int))off_2BF4C;
    torchSleepAssertion = self->_torchSleepAssertion;
    v3 = off_2BF4C;
    self->_torchSleepAssertion = 0;
    if ( v3 != NULL )
      v5(torchSleepAssertion);
  }
}

- (void)flashlightPressed:(id)a3 {
  int v3; 
  unsigned int v4; 
  id v5; 
  bool v6; 

  objc_msgSend(self, "keepAwake");
  v3 = false;
  if ( self->_torchRequestedOn == 0 )
    v3 = self->_fallbackTorchOn == 0;
  v4 = self->_torchRequestSerial + 1;
  self->_torchRequestSerial = v4;
  objc_msgSend([NSObject class], "cancelPreviousPerformRequestsWithTarget:selector:object:", self, "reassertRequestedFlashlight", 0);
  if ( !v3 )
    goto LABEL_9;
  if ( sub_1714C(&self->_torchSleepAssertion) == 0 )
  {
    self->_torchRequestedOn = 0;
    self->_fallbackTorchOn = 0;
    goto LABEL_9;
  }
  v5 = (id)objc_msgSend(self, "turnOnFlashlightHardware");
  v6 = v5 == NULL;
  LOBYTE(v5) = v5 != NULL;
  self->_torchRequestedOn = (char)v5;
  self->_fallbackTorchOn = (char)v5;
  if ( v6 )
  {
LABEL_9:
    objc_msgSend(self, "stopRequestedFlashlight");
    goto LABEL_10;
  }
  objc_msgSend(self, "scheduleFlashlightKeepAliveForSerial:", v4);
LABEL_10:
  objc_msgSend(self, "refreshSwitchButtons");
}

- (void)launchShortcutIdentifierWhenUnlocked:(id)a3 remainingChecks:(unsigned int)a4 {
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  long long v8; 
  long long v9; 
  long long v10; 
  long long v11; 
  dispatch_time_t v15; 
  UIApplication *v16; 
  uint32_t block[8]; 
  long long v18; 
  long long v19; 
  long long v20; 
  long long v21; 
  long long v22; 
  long long v23; 
  long long v24; 
  long long v25; 

  v18 = v4;
  v19 = v5;
  v20 = v6;
  v21 = v7;
  v22 = v8;
  v23 = v9;
  v24 = v10;
  v25 = v11;
  if ( objc_msgSend(a3, "length") != NULL )
  {
    if ( sub_EA54() != 0 )
    {
      if ( a4 != 0 )
      {
        v15 = dispatch_time(0, 200000000);
        block[4] = &dword_28440;
        block[5] = self;
        block[2] = 0;
        block[3] = sub_178D8;
        block[0] = _NSConcreteStackBlock;
        block[1] = -1040187392;
        block[6] = a3;
        block[7] = a4;
        dispatch_after(v15, &_dispatch_main_q, (dispatch_block_t)block);
      }
    }
    else
    {
      v16 = objc_msgSend([UIApplication class], "sharedApplication");
      objc_msgSend(v16, "launchApplicationWithIdentifier:suspended:", a3, 0);
    }
  }
}

- (void)openShortcut:(id)a3 {
  unsigned int v4; 
  CFStringRef v5; 
  dispatch_time_t v6; 
  uint32_t v7[7]; 

  v4 = (unsigned int)objc_msgSend(a3, "tag") - 1;
  if ( v4 <= 2 )
  {
    objc_msgSend(self, "closeAnimated:", 0);
    v5 = cs_shortcut_ids[v4];
    if ( sub_EA54() != 0 )
    {
      sub_179C6();
      v6 = dispatch_time(0, 350000000);
      v7[4] = &dword_28414;
      v7[5] = self;
      v7[0] = _NSConcreteStackBlock;
      v7[1] = -1040187392;
      v7[6] = v5;
      v7[2] = 0;
      v7[3] = sub_17A18;
      dispatch_after(v6, &_dispatch_main_q, (dispatch_block_t)v7);
    }
    else
    {
      objc_msgSend(self, "launchShortcutIdentifierWhenUnlocked:remainingChecks:", v5, 0);
    }
  }
}

- (void)openNowPlayingApplication:(id)a3 {
  CFStringRef v4; 
  id v5; 
  id v6; 
  CFStringRef v7; 
  dispatch_time_t v8; 
  uint32_t v9[7]; 

  objc_msgSend(self, "cancelBackgroundPlayback");
  v4 = (CFStringRef )sub_CF98();
  if ( objc_msgSend(v4, "length") == NULL )
  {
    v5 = sub_10ECA();
    v4 = (CFStringRef )objc_msgSend(v5, "objectForKey:", @"bundle");
  }
  v6 = objc_msgSend(v4, "length");
  objc_msgSend(self, "closeAnimated:", 0);
  v7 = @"com.apple.mobileipod";
  if ( v6 != NULL )
    v7 = v4;
  if ( sub_EA54() != 0 )
  {
    sub_179C6();
    v8 = dispatch_time(0, 350000000);
    v9[2] = 0;
    v9[3] = sub_17B44;
    v9[0] = _NSConcreteStackBlock;
    v9[1] = -1040187392;
    v9[6] = v7;
    v9[4] = &dword_28414;
    v9[5] = self;
    dispatch_after(v8, &_dispatch_main_q, (dispatch_block_t)v9);
  }
  else
  {
    objc_msgSend(self, "launchShortcutIdentifierWhenUnlocked:remainingChecks:", v7, 0);
  }
}

- (void)beginBrightnessTransaction {
  void *v3; 
  void *v4; 
  void *v5; 

  if ( self->_brightnessTransaction == NULL )
  {
    if ( byte_2BF5C != 0 )
      goto LABEL_3;
    byte_2BF5C = 1;
    v3 = dlsym((void *)0xFFFFFFFE, "BKSDisplayBrightnessTransactionCreate");
    off_2BF54 = v3;
    if ( v3 == NULL )
    {
      v5 = dlopen("/System/Library/PrivateFrameworks/BackBoardServices.framework/BackBoardServices", 5);
      dword_2BF58 = (int)v5;
      if ( v5 == NULL )
      {
LABEL_3:
        v3 = off_2BF54;
      }
      else
      {
        v3 = dlsym(v5, "BKSDisplayBrightnessTransactionCreate");
        off_2BF54 = v3;
      }
      if ( v3 == NULL )
      {
        v4 = NULL;
LABEL_8:
        self->_brightnessTransaction = v4;
        return;
      }
    }
    v4 = (void *)((int (__fastcall *)(const CFAllocatorRef))v3)(kCFAllocatorDefault);
    goto LABEL_8;
  }
}

- (void)endBrightnessTransaction {
  void *brightnessTransaction; 

  brightnessTransaction = self->_brightnessTransaction;
  if ( brightnessTransaction != NULL )
  {
    CFRelease(brightnessTransaction);
    self->_brightnessTransaction = NULL;
  }
}

- (void)brightnessTrackingBegan:(id)a3 {
  objc_msgSend(self, "keepAwake");
  objc_msgSend(self, "beginBrightnessTransaction");
}

- (void)brightnessChanged:(id)a3 {
  float v5; 
  int extraDimEnabled; 
  float v7; 
  float v8; 
  int v9; 
  int v10; 
  int v11; 
  void *v12; 
  int v13; 
  int v14; 
  void *v15; 
  void *v16; 
  int v17; 
  int v18; 
  int v19; 
  int v20; 
  int v21; 

  objc_msgSend(self, "keepAwake");
  objc_msgSend(self, "beginBrightnessTransaction");
  v5 = cs_coerce_float(objc_msgSend(a3, "value"));
  if ( v5 > (float)(cs_coerce_float(objc_msgSend(a3, "minimumValue")) + 0.0001f) )
  {
    extraDimEnabled = (unsigned char)self->_extraDimEnabled;
    self->_brightnessMinimumPromptArmed = 1;
    if ( extraDimEnabled != 0 )
    {
      self->_extraDimEnabled = 0;
      CFPreferencesSetAppValue(@"ExtraDimEnabled", kCFBooleanFalse, @"com.controlsix.ios6");
      CFPreferencesAppSynchronize(@"com.controlsix.ios6");
      objc_msgSend(self, "setExtraDimmingVisible:", 0);
    }
  }
  if ( self->_extraDimEnabled == 0
    || (v7 = cs_coerce_float(objc_msgSend(a3, "value")),
        v8 = cs_coerce_float(objc_msgSend(a3, "minimumValue")),
        v7 > (float)(v8 + 0.0001f)) )
  {
    v8 = cs_coerce_float(objc_msgSend(a3, "value"));
  }
  sub_1644C(cs_lodword(v8), v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21);
}

- (void)offerExtraDimmingIfNeeded {
  UISlider *brightness; 
  float v4; 
  UIAlertView *v5; 
  UIAlertView *v6; 
  UIAlertView *v7; 
  CSPanelWindow *v8; 
  CSPanelWindow *v9; 
  CSPanelWindow *window; 
  float v11; 
  uint32_t block[7]; 

  if ( sub_69CC() )
  {
    brightness = self->_brightness;
    if ( brightness != NULL )
    {
      v4 = cs_coerce_float(objc_msgSend(brightness, "value"));
      if ( v4 <= (float)(cs_coerce_float(objc_msgSend(self->_brightness, "minimumValue")) + 0.0001f)
        && self->_brightnessMinimumPromptArmed != 0
        && self->_extraDimPromptVisible == 0
        && self->_extraDimEnabled == 0 )
      {
        self->_brightnessMinimumPromptArmed = 0;
        self->_extraDimPromptVisible = 1;
        v5 = objc_msgSend([UIAlertView class], "alloc");
        v6 = objc_msgSend(v5, "initWithTitle:message:delegate:cancelButtonTitle:otherButtonTitles:", @"Dim Screen Further?", @"Enable additional software dimming?", self, @"No", @"Yes", 0);
        v7 = objc_msgSend(v6, "autorelease");
        objc_msgSend(v7, "setTag:", 616);
        self->_extraDimAlert = v7;
        objc_msgSend(v7, "show");
        v8 = (CSPanelWindow *)objc_msgSend(v7, "window");
        if ( v8 != NULL )
        {
          v9 = v8;
          window = self->_window;
          if ( v9 != window )
          {
            v11 = cs_coerce_float(objc_msgSend(window, "windowLevel"));
            objc_msgSend(v9, "setWindowLevel:", (float)(v11 + 1.0));
          }
        }
        block[2] = 0;
        block[3] = sub_17F20;
        block[0] = _NSConcreteStackBlock;
        block[1] = -1040187392;
        block[6] = self;
        block[4] = &dword_28414;
        block[5] = v7;
        dispatch_async(&_dispatch_main_q, (dispatch_block_t)block);
      }
    }
  }
}

- (void)brightnessStep:(id)a3 {
  UISlider *brightness; 
  UISlider *v4; 
  id v5; 
  UIScreen *v6; 
  float v7; 
  id v8; 
  float *v9; 
  float v10; 

  brightness = self->_brightness;
  if ( brightness != NULL )
    objc_msgSend(brightness, "value");
  if ( self->_extraDimEnabled == 0 )
  {
    v6 = objc_msgSend([UIScreen class], "mainScreen");
    v5 = objc_msgSend(v6, "brightness");
    goto LABEL_7;
  }
  v4 = self->_brightness;
  if ( v4 != NULL )
  {
    v5 = objc_msgSend(v4, "minimumValue");
LABEL_7:
    v7 = *(float *)&v5;
    goto LABEL_9;
  }
  v7 = 0.0;
LABEL_9:
  v8 = objc_msgSend(a3, "tag");
  v9 = &flt_181EC;
  if ( (int)v8 < 0 )
    v9 = &flt_181F0;
  v10 = 0.0;
  if ( (float)(v7 + *v9) > 0.0 )
    v10 = v7 + *v9;
  if ( v10 > 1.0 )
    v10 = 1.0;
  objc_msgSend(self->_brightness, "setValue:", v10);
  objc_msgSend(self, "brightnessChanged:", self->_brightness);
  objc_msgSend(self, "endBrightnessTransaction");
  objc_msgSend(self, "offerExtraDimmingIfNeeded");
}

- (void)volumeChanged:(id)a3 {
  UISlider *settingsMediaVolume; 
  id v5; 

  objc_msgSend(self, "keepAwake");
  objc_msgSend(a3, "value");
  sub_18330((int)@"Audio/Video");
  settingsMediaVolume = self->_settingsMediaVolume;
  if ( settingsMediaVolume != NULL && objc_msgSend(settingsMediaVolume, "isTracking") == NULL )
  {
    v5 = objc_msgSend(a3, "value");
    objc_msgSend(self->_settingsMediaVolume, "setValue:", v5);
  }
}

- (void)volumeStep:(id)a3 {
  UISlider *volume; 
  float v6; 
  float v7; 
  id v8; 
  void (__fastcall *v9)(int, int, int, int, int, int, int, int, int); 
  float v10; 
  UISlider *v11; 
  float v12; 

  volume = self->_volume;
  if ( volume != NULL )
    v6 = cs_coerce_float(objc_msgSend(volume, "value"));
  else
    v6 = 0.5;
  v12 = v6;
  sub_DEA8((int)@"Audio/Video", (int)&v12);
  v7 = v12;
  v8 = objc_msgSend(a3, "tag");
  v9 = sub_1846C;
  if ( (int)v8 < 0 )
    v9 = (void (__fastcall *)(int, int, int, int, int, int, int, int, int))(void*)0;
  v10 = 0.0;
  if ( (float)(v7 + *(float *)v9) > 0.0 )
    v10 = v7 + *(float *)v9;
  if ( v10 > 1.0 )
    v10 = 1.0;
  v11 = self->_volume;
  v12 = v10;
  objc_msgSend(v11, "setValue:", v10);
  objc_msgSend(self, "volumeChanged:", self->_volume);
}

- (id)settingsLabel:(id)a3 y:(float)a4 {
  UILabel *v7; 
  UIView *settingsCard; 
  UILabel *v9; 
  float v10; 
  UILabel *v11; 
  UILabel *v12; 
  UIColor *v13; 
  UIColor *v14; 
  UIFont *v15; 
  UIColor *v16; 
  long long v18; 
  long long v19; 

  v7 = objc_msgSend([UILabel class], "alloc");
  settingsCard = self->_settingsCard;
  v9 = v7;
  if ( settingsCard != NULL )
  {
    objc_msgSend_stret(&v18, settingsCard, "bounds");
    v10 = *(float *)&v19 + -28.0;
  }
  else
  {
    v18 = 0;
    v19 = 0;
    v10 = -28.0;
  }
  v11 = objc_msgSend(v9, "initWithFrame:", 1096810496, a4, v10, 1101004800, v18, v19);
  v12 = objc_msgSend(v11, "autorelease");
  objc_msgSend(v12, "setText:", a3);
  v13 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v12, "setBackgroundColor:", v13);
  v14 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 1065353216, 1063675494);
  objc_msgSend(v12, "setTextColor:", v14);
  v15 = objc_msgSend([UIFont class], "boldSystemFontOfSize:", 1094713344);
  objc_msgSend(v12, "setFont:", v15);
  v16 = objc_msgSend([UIColor class], "colorWithWhite:alpha:", 0, 1060320051);
  objc_msgSend(v12, "setShadowColor:", v16);
  objc_msgSend(v12, "setShadowOffset:", 0, -1082130432);
  objc_msgSend(self->_settingsCard, "addSubview:", v12);
  return v12;
}

- (BOOL)autoBrightnessEnabled {
  return CFPreferencesGetAppBooleanValue(@"BKEnableALS", @"com.apple.backboardd", NULL);
}

- (void)refreshExpandedSettings {
  long long v2; 
  long long v3; 
  int expandedSettings; 
  UISlider *settingsMediaVolume; 
  int v7; 
  UISlider *settingsRingerVolume; 
  int v9; 
  id v10; 
  float v11; 
  bool v12; 
  id v13; 
  int v14; 
  char v15; 
  NSString *v16; 
  float v17; 
  long long v18; 
  long long v19; 

  v18 = v2;
  v19 = v3;
  expandedSettings = self->_expandedSettings;
  if ( expandedSettings != 0 )
  {
    if ( expandedSettings == 2 )
    {
      settingsMediaVolume = self->_settingsMediaVolume;
      v7 = 1;
      settingsRingerVolume = self->_settingsRingerVolume;
      v9 = 0;
      do
      {
        if ( objc_msgSend(settingsMediaVolume, "isTracking") == NULL )
        {
          v17 = 0.0;
          v10 = sub_DEA8((int)cs_volume_categories[v9], (int)&v17);
          objc_msgSend(settingsMediaVolume, "setEnabled:", v10);
          if ( v10 != NULL )
          {
            v11 = 0.0;
            if ( v17 > 0.0 )
              v11 = v17;
            if ( v11 > 1.0 )
              v11 = 1.0;
            objc_msgSend(settingsMediaVolume, "setValue:", v11);
          }
        }
        v12 = v7 << 31 == 0;
        v9 = 1;
        v7 = 0;
        settingsMediaVolume = settingsRingerVolume;
      }
      while ( !v12 );
    }
    else
    {
      v13 = (id)objc_msgSend(self, "autoBrightnessEnabled");
      objc_msgSend(self->_settingsAutoBrightness, "setOn:", v13);
      v14 = sub_69CC();
      objc_msgSend(self->_settingsExtraDim, "setEnabled:", v14);
      v15 = v14;
      if ( v14 )
        v15 = 1;
      objc_msgSend(self->_settingsExtraDim, "setOn:", (unsigned char)v15 & (self->_extraDimEnabled != 0));
      objc_msgSend(self->_settingsDimStrength, "setEnabled:", v14);
      v16 = objc_msgSend([NSString class], "stringWithFormat:", @"Dimming: %.0f%% · 21:00–06:00", (float)(self->_extraDimStrength * 100.0));
      objc_msgSend(self->_settingsDimCaption, "setText:", v16);
    }
  }
}

- (void)settingsVolumeChanged:(id)a3 {
  CFStringRef v5; 
  id v6; 

  objc_msgSend(self, "keepAwake");
  v5 = @"Audio/Video";
  if ( self->_settingsRingerVolume == a3 )
    v5 = @"Ringtone";
  objc_msgSend(a3, "value");
  if ( sub_18330((int)v5) != NULL && self->_settingsMediaVolume == a3 )
  {
    v6 = objc_msgSend(a3, "value");
    objc_msgSend(self->_volume, "setValue:", v6);
  }
}

- (void)settingsAutoBrightnessChanged:(id)a3 {
  id v5; 
  CFPropertyListRef *v6; 
  id v7; 

  objc_msgSend(self, "keepAwake");
  if ( off_2BEEC != NULL
    || (dlopen("/System/Library/PrivateFrameworks/GraphicsServices.framework/GraphicsServices", 1),
        off_2BEEC = (int (__fastcall *)(uint32_t, uint32_t))dlsym((void *)0xFFFFFFFE, "GSSendAppPreferencesChanged"),
        off_2BEEC != NULL) )
  {
    v5 = objc_msgSend(a3, "isOn");
    v6 = (CFPropertyListRef *)&kCFBooleanTrue;
    if ( v5 == NULL )
      v6 = (CFPropertyListRef *)&kCFBooleanFalse;
    CFPreferencesSetAppValue(@"BKEnableALS", *v6, @"com.apple.backboardd");
    CFPreferencesAppSynchronize(@"com.apple.backboardd");
    ((void(*)(id,id))off_2BEEC)(@"com.apple.backboardd", @"BKEnableALS");
  }
  else
  {
    v7 = (id)objc_msgSend(self, "autoBrightnessEnabled");
    objc_msgSend(a3, "setOn:", v7);
  }
}

- (void)settingsExtraDimChanged:(id)a3 {
  const CFBooleanRef *v5; 
  int v6; 
  CFBooleanRef v7; 

  objc_msgSend(self, "keepAwake");
  if ( objc_msgSend(a3, "isOn") != NULL )
  {
    v5 = &kCFBooleanTrue;
    v6 = sub_69CC();
    if ( v6 << 24 == 0 )
      v5 = &kCFBooleanFalse;
    v7 = *v5;
    self->_extraDimEnabled = v6;
  }
  else
  {
    self->_extraDimEnabled = 0;
    v7 = kCFBooleanFalse;
  }
  CFPreferencesSetAppValue(@"ExtraDimEnabled", v7, @"com.controlsix.ios6");
  CFPreferencesAppSynchronize(@"com.controlsix.ios6");
  objc_msgSend(self, "setExtraDimmingVisible:", self->_extraDimEnabled);
  objc_msgSend(self, "scheduleNextExtraDimBoundary");
  objc_msgSend(self, "refreshExpandedSettings");
}

- (void)settingsDimStrengthChanged:(id)a3 {
  float v5; 
  float v6; 
  int extraDimEnabled; 
  CALayer *v8; 
  NSString *v9; 

  objc_msgSend(self, "keepAwake");
  v5 = cs_coerce_float(objc_msgSend(a3, "value"));
  v6 = 0.1f;
  if ( v5 > 0.1f )
    v6 = v5;
  if ( v6 > 0.75 )
    v6 = 0.75;
  extraDimEnabled = (unsigned char)self->_extraDimEnabled;
  self->_extraDimStrength = v6;
  if ( extraDimEnabled != 0 && sub_69CC() )
  {
    v8 = objc_msgSend(self->_extraDimView, "layer");
    objc_msgSend(v8, "removeAllAnimations");
    objc_msgSend(self->_extraDimView, "setAlpha:", self->_extraDimStrength);
  }
  v9 = objc_msgSend([NSString class], "stringWithFormat:", @"Dimming: %.0f%% · 21:00–06:00", (float)(self->_extraDimStrength * 100.0));
  objc_msgSend(self->_settingsDimCaption, "setText:", v9);
}

- (void)settingsDimStrengthEnded:(id)a3 {
  NSNumber *v3; 

  v3 = objc_msgSend([NSNumber class], "numberWithFloat:", self->_extraDimStrength);
  CFPreferencesSetAppValue(@"ExtraDimStrength", v3, @"com.controlsix.ios6");
  CFPreferencesAppSynchronize(@"com.controlsix.ios6");
}

- (void)updateDisclosureArrows {
  long long v2; 
  long long v3; 
  long long v4; 
  UIView *volumeRow; 
  UIView *brightnessRow; 
  int v7; 
  int v8; 
  NSArray *v9; 
  id v10; 
  float v11; 
  CFStringRef v12; 
  long long v13; 
  long long v14; 
  CGFloat a; 
  CGFloat c; 
  CGFloat d; 
  CGFloat ty; 
  CGFloat tx; 
  id v20; 
  UIView *v21; 
  CGFloat b; 
  CFStringRef v24; 
  int v25; 
  CGAffineTransform v26; 
  long long v27; 
  long long v28; 
  long long v29; 

  v27 = v2;
  v28 = v3;
  v29 = v4;
  volumeRow = self->_volumeRow;
  brightnessRow = self->_brightnessRow;
  v21 = volumeRow;
  v7 = 1;
  v8 = 1;
  do
  {
    v25 = v8;
    v9 = objc_msgSend(brightnessRow, "subviews");
    v10 = objc_msgSend(v9, "objectAtIndex:", 0);
    if ( self->_expandedSettings == v7 )
    {
      v26 = CGAffineTransformMakeRotation(3.1415927f);
      v11 = 1.0;
      v12 = @"Expanded";
    }
    else
    {
      v11 = 0.7f;
      v13 = *(uint64_t *)&CGAffineTransformIdentity.c;
      v14 = *(uint64_t *)&CGAffineTransformIdentity.tx;
      *(uint64_t *)&v26.a = *(uint64_t *)&CGAffineTransformIdentity.a;
      *(uint64_t *)&v26.c = v13;
      *(uint64_t *)&v26.tx = v14;
      v12 = @"Collapsed";
    }
    v24 = v12;
    a = v26.a;
    b = v26.b;
    c = v26.c;
    d = v26.d;
    tx = v26.tx;
    ty = v26.ty;
    v20 = objc_msgSend(v10, "imageView");
    objc_msgSend(v20, "setTransform:", a, b, c, d, tx, ty);
    objc_msgSend(v10, "setAlpha:", v11);
    objc_msgSend(v10, "setAccessibilityValue:", v24);
    v7 = 2;
    v8 = 0;
    brightnessRow = v21;
  }
  while ( v25 << 31 != 0 );
}

- (void)dismissExpandedSettingsAnimated:(BOOL)a3 {
  int v4; 
  unsigned int v5; 
  double *v6; 
  long long v7; 
  uint32_t v8[7]; 
  uint32_t v9[6]; 

  if ( self->_settingsBackdrop != NULL )
  {
    v4 = a3;
    v5 = self->_settingsAnimationSerial + 1;
    self->_expandedSettings = 0;
    self->_settingsAnimationSerial = v5;
    objc_msgSend(self, "updateDisclosureArrows");
    objc_msgSend(self->_settingsBackdrop, "setUserInteractionEnabled:", 0);
    v6 = &dbl_18DC0;
    if ( v4 == 0 )
      v6 = &dbl_18DC8;
    v7 = *(uint64_t *)v6;
    v9[4] = &dword_28300;
    v8[6] = v5;
    v8[4] = &stru_28378;
    v9[0] = _NSConcreteStackBlock;
    v9[1] = -1040187392;
    v8[0] = _NSConcreteStackBlock;
    v8[1] = -1040187392;
    v8[2] = 0;
    v8[3] = sub_18E64;
    v9[3] = sub_18DD0;
    v9[5] = self;
    v9[2] = 0;
    v8[5] = self;
    objc_msgSend([UIView class], "animateWithDuration:delay:options:animations:completion:", v7, 0, 0, 4, v9, v8);
  }
}

- (void)settingsBackdropPressed:(id)a3 {
  objc_msgSend(self, "keepAwake");
  objc_msgSend(self, "dismissExpandedSettingsAnimated:", 1);
}

- (void)expandedSettingsPressed:(id)a3 {
  long long v3; 
  long long v4; 
  id expandedSettings; 
  UIControl *v8; 
  CSPanelView *panel; 
  UIControl *v10; 
  CGFloat height; 
  CGPoint origin; 
  CGFloat width; 
  UIControl *v14; 
  UIControl *v15; 
  UIColor *v16; 
  UIView *v17; 
  UIView *volumeRow; 
  UIView *v19; 
  float MaxY; 
  CSPanelView *v21; 
  float v22; 
  UIView *v23; 
  UIColor *v24; 
  CALayer *v25; 
  UIView *v26; 
  CGFloat v27; 
  CSPanelView *v28; 
  float v29; 
  float v30; 
  UIView *settingsCard; 
  NSArray *v32; 
  id v33; 
  id v34; 
  id v35; 
  id v36; 
  int v37; 
  void *i; 
  UIView *v39; 
  float v40; 
  CSInsetView *v41; 
  UIView *v42; 
  CSInsetView *v43; 
  CSInsetView *v44; 
  CSInsetView *v45; 
  UIColor *v46; 
  CFStringRef v47; 
  float v48; 
  UISlider *v49; 
  UISlider *v50; 
  id v51; 
  UIFont *v52; 
  CSController *v53; 
  UISwitch *v54; 
  UISwitch *v55; 
  UISwitch *v56; 
  UISwitch *settingsAutoBrightness; 
  float v58; 
  UISwitch *v59; 
  int v60; 
  UISwitch *v61; 
  UISwitch *v62; 
  UISwitch *v63; 
  UISwitch *settingsExtraDim; 
  float v65; 
  UISwitch *v66; 
  int v67; 
  UISlider *v68; 
  UIFont *v69; 
  CSController *v70; 
  uint32_t v71[6]; 
  CGAffineTransform v72; 
  long long v73; 
  long long v74; 
  long long v75; 
  long long v76; 
  long long v77; 
  long long v78; 
  uint8_t v79[16]; 
  CGRect v80; 
  uint8_t v81[64]; 
  long long v82; 
  long long v83; 
  CGRect rect; 
  CGRect v85; 

  v82 = v3;
  v83 = v4;
  objc_msgSend(self, "keepAwake");
  expandedSettings = (id)self->_expandedSettings;
  if ( expandedSettings == objc_msgSend(a3, "tag") )
  {
    objc_msgSend(self, "dismissExpandedSettingsAnimated:", 1);
    return;
  }
  v70 = self;
  if ( self->_settingsBackdrop == NULL )
  {
    v8 = objc_msgSend([UIControl class], "alloc");
    panel = self->_panel;
    v10 = v8;
    if ( panel != NULL )
    {
      objc_msgSend_stret(&v80, panel, "bounds");
      height = v80.size.height;
      origin = v80.origin;
      width = v80.size.width;
    }
    else
    {
      width = 0.0;
      origin = CGPointZero;
      memset(&v80, 0, sizeof(v80));
      height = 0.0;
    }
    v14 = objc_msgSend(v10, "initWithFrame:", origin, width, height);
    v15 = objc_msgSend(v14, "autorelease");
    self->_settingsBackdrop = v15;
    objc_msgSend(v15, "setAutoresizingMask:", 18);
    v16 = objc_msgSend([UIColor class], "clearColor");
    objc_msgSend(self->_settingsBackdrop, "setBackgroundColor:", v16);
    objc_msgSend(self->_settingsBackdrop, "addTarget:action:forControlEvents:", self, @selector(settingsBackdropPressed:), 64);
    objc_msgSend(self->_panel, "addSubview:", self->_settingsBackdrop);
    v17 = objc_msgSend([UIView class], "alloc");
    volumeRow = self->_volumeRow;
    v19 = v17;
    if ( volumeRow != NULL )
    {
      objc_msgSend_stret(&v80, volumeRow, "frame");
      rect = v80;
    }
    else
    {
      rect.size.height = 0.0;
      rect.size.width = 0.0;
      rect.origin.y = 0.0;
      memset(&v80, 0, sizeof(v80));
      rect.origin.x = 0.0;
    }
    MaxY = CGRectGetMaxY(rect);
    v21 = self->_panel;
    if ( v21 != NULL )
    {
      objc_msgSend_stret(&v80, v21, "bounds");
      v22 = v80.size.width;
    }
    else
    {
      v22 = 0.0;
      memset(&v80, 0, sizeof(v80));
    }
    v23 = objc_msgSend(v19, "initWithFrame:", 1090519040, (float)(MaxY + 6.0), (float)(v22 + -16.0), 1127350272);
    self->_settingsCard = objc_msgSend(v23, "autorelease");
    v24 = objc_msgSend([UIColor class], "scrollViewTexturedBackgroundColor");
    objc_msgSend(self->_settingsCard, "setBackgroundColor:", v24);
    v25 = objc_msgSend(self->_settingsCard, "layer");
    objc_msgSend(v25, "setCornerRadius:", 1090519040);
    objc_msgSend(self->_settingsCard, "setClipsToBounds:", 1);
    objc_msgSend(self->_settingsBackdrop, "addSubview:", self->_settingsCard);
  }
  v26 = self->_volumeRow;
  if ( v26 != NULL )
  {
    objc_msgSend_stret(&v80, v26, "frame");
    v85 = v80;
  }
  else
  {
    v85.size.height = 0.0;
    v85.size.width = 0.0;
    v85.origin.y = 0.0;
    v85.origin.x = 0.0;
    memset(&v80, 0, sizeof(v80));
  }
  v27 = CGRectGetMaxY(v85);
  v28 = self->_panel;
  v29 = v27 + 6.0;
  if ( v28 != NULL )
  {
    objc_msgSend_stret(&v80, v28, "bounds");
    v30 = v80.size.width + -16.0;
  }
  else
  {
    memset(&v80, 0, sizeof(v80));
    v30 = -16.0;
  }
  objc_msgSend(self->_settingsCard, "setFrame:", 1090519040, v29, v30, 1127350272);
  ++self->_settingsAnimationSerial;
  self->_expandedSettings = (int)objc_msgSend(a3, "tag");
  settingsCard = self->_settingsCard;
  v77 = 0;
  v78 = 0;
  memset(v79, 0, sizeof(v79));
  v32 = objc_msgSend(settingsCard, "subviews");
  v33 = objc_msgSend(v32, "copy");
  v34 = objc_msgSend(v33, "autorelease");
  v35 = objc_msgSend(v34, "countByEnumeratingWithState:objects:count:", &v77, v81, 16);
  if ( v35 != NULL )
  {
    v36 = v35;
    v37 = *(uint32_t *)v78;
    do
    {
      for ( i = NULL; i != v36; i = (char *)i + 1 )
      {
        if ( *(uint32_t *)v78 != v37 )
          objc_enumerationMutation(v34);
        objc_msgSend(*(id *)(cs_hidword(v77) + 4 * (uint32_t)i), "removeFromSuperview");
      }
      v36 = objc_msgSend(v34, "countByEnumeratingWithState:objects:count:", &v77, v81, 16);
    }
    while ( v36 != NULL );
  }
  self->_settingsMediaVolume = 0u;
  self->_settingsRingerVolume = 0u;
  self->_settingsDimStrength = 0u;
  self->_settingsAutoBrightness = 0u;
  self->_settingsExtraDim = NULL;
  v39 = self->_settingsCard;
  self->_settingsDimCaption = NULL;
  if ( v39 != NULL )
  {
    objc_msgSend_stret(&v80, v39, "bounds");
    v40 = v80.size.width;
  }
  else
  {
    v40 = 0.0;
  }
  v41 = objc_msgSend([CSInsetView class], "alloc");
  v42 = self->_settingsCard;
  v43 = v41;
  if ( v42 != NULL )
  {
    objc_msgSend_stret(&v80, v42, "bounds");
    v44 = objc_msgSend(v43, "initWithFrame:", *(uint64_t *)&v80.origin, v80.size.width, v80.size.height);
  }
  else
  {
    memset(&v80, 0, sizeof(v80));
    v44 = objc_msgSend(v41, "initWithFrame:", 0, 0, 0, 0);
  }
  v45 = objc_msgSend(v44, "autorelease");
  v46 = objc_msgSend([UIColor class], "clearColor");
  objc_msgSend(v45, "setBackgroundColor:", v46);
  objc_msgSend(v45, "setUserInteractionEnabled:", 0);
  objc_msgSend(self->_settingsCard, "addSubview:", v45);
  v47 = @"Volume";
  if ( self->_expandedSettings == 1 )
    v47 = @"Brightness";
  objc_msgSend(self, "settingsLabel:y:", v47, 1090519040);
  if ( self->_expandedSettings != 2 )
  {
    objc_msgSend(self, "settingsLabel:y:", @"Auto-Brightness", 1110704128);
    v54 = objc_msgSend([UISwitch class], "alloc");
    v55 = objc_msgSend(v54, "initWithFrame:", CGRectZero.origin.x, CGRectZero.origin.y, CGRectZero.size.width, CGRectZero.size.height);
    v56 = objc_msgSend(v55, "autorelease");
    self->_settingsAutoBrightness = v56;
    if ( v56 != NULL )
    {
      objc_msgSend_stret(&v80, v56, "bounds");
      settingsAutoBrightness = self->_settingsAutoBrightness;
      v58 = (float)(v40 - v80.size.width) + -12.0;
      if ( settingsAutoBrightness != NULL )
      {
        objc_msgSend_stret(&v75, settingsAutoBrightness, "bounds");
        v59 = self->_settingsAutoBrightness;
        v60 = v76;
        if ( v59 != NULL )
        {
          objc_msgSend_stret(&v73, v59, "bounds");
          objc_msgSend(self->_settingsAutoBrightness, "setFrame:", v58, 1109393408, v60, cs_hidword(v74));
          goto LABEL_44;
        }
LABEL_43:
        v73 = 0;
        v74 = 0;
        objc_msgSend(NULL, "setFrame:", v58, 1109393408, v60, 0);
LABEL_44:
        v53 = self;
        objc_msgSend(self->_settingsAutoBrightness, "addTarget:action:forControlEvents:", self, @selector(settingsAutoBrightnessChanged:), 4096);
        objc_msgSend(self->_settingsAutoBrightness, "setAccessibilityLabel:", @"Auto-Brightness");
        objc_msgSend(v53->_settingsCard, "addSubview:", v53->_settingsAutoBrightness);
        objc_msgSend(self, "settingsLabel:y:", @"Extra Dim", 1118306304);
        v61 = objc_msgSend([UISwitch class], "alloc");
        v62 = objc_msgSend(v61, "initWithFrame:", CGRectZero.origin.x, CGRectZero.origin.y, CGRectZero.size.width, CGRectZero.size.height);
        v63 = objc_msgSend(v62, "autorelease");
        self->_settingsExtraDim = v63;
        if ( v63 != NULL )
        {
          objc_msgSend_stret(&v80, v63, "bounds");
          settingsExtraDim = self->_settingsExtraDim;
          v65 = (float)(v40 - v80.size.width) + -12.0;
          if ( settingsExtraDim != NULL )
          {
            objc_msgSend_stret(&v75, settingsExtraDim, "bounds");
            v66 = self->_settingsExtraDim;
            v67 = v76;
            if ( v66 != NULL )
            {
              objc_msgSend_stret(&v73, v66, "bounds");
              objc_msgSend(v70->_settingsExtraDim, "setFrame:", v65, 1117650944, v67, cs_hidword(v74));
LABEL_51:
              objc_msgSend(v70->_settingsExtraDim, "addTarget:action:forControlEvents:", v70, @selector(settingsExtraDimChanged:), 4096);
              objc_msgSend(v70->_settingsExtraDim, "setAccessibilityLabel:", @"Extra Dim, available 21:00 to 06:00");
              objc_msgSend(v70->_settingsCard, "addSubview:", v70->_settingsExtraDim);
              v68 = objc_msgSend(v70, "sliderWithFrame:action:", 1096810496, 1122631680, (float)(v40 + -28.0), 1106247680, "settingsDimStrengthChanged:");
              v70->_settingsDimStrength = v68;
              objc_msgSend(v68, "setMinimumValue:", 1036831949);
              objc_msgSend(v70->_settingsDimStrength, "setMaximumValue:", 1061158912);
              objc_msgSend(v70->_settingsDimStrength, "setValue:", v70->_extraDimStrength);
              objc_msgSend(v70->_settingsDimStrength, "setAccessibilityLabel:", @"Extra dim strength");
              objc_msgSend(v70->_settingsDimStrength, "addTarget:action:forControlEvents:", v70, @selector(settingsDimStrengthEnded:), 448);
              objc_msgSend(v70->_settingsCard, "addSubview:", v70->_settingsDimStrength);
              v70->_settingsDimCaption = (UILabel *)objc_msgSend(v70, "settingsLabel:y:", @"", 1125449728);
              v69 = objc_msgSend([UIFont class], "systemFontOfSize:", 1093664768);
              objc_msgSend(v70->_settingsDimCaption, "setFont:", v69);
              objc_msgSend(v70, "refreshExpandedSettings");
              goto LABEL_52;
            }
LABEL_50:
            v73 = 0;
            v74 = 0;
            objc_msgSend(NULL, "setFrame:", v65, 1117650944, v67, 0);
            goto LABEL_51;
          }
        }
        else
        {
          memset(&v80, 0, sizeof(v80));
          v65 = v40 + -12.0;
        }
        v67 = 0;
        v75 = 0;
        v76 = 0;
        goto LABEL_50;
      }
    }
    else
    {
      memset(&v80, 0, sizeof(v80));
      v58 = v40 + -12.0;
    }
    v60 = 0;
    v75 = 0;
    v76 = 0;
    goto LABEL_43;
  }
  objc_msgSend(self, "settingsLabel:y:", @"Music & Video", 1107820544);
  v48 = v40 + -28.0;
  v49 = objc_msgSend(self, "sliderWithFrame:action:", 1096810496, 1113063424, v48, 1106247680, "settingsVolumeChanged:");
  self->_settingsMediaVolume = v49;
  objc_msgSend(v49, "setAccessibilityLabel:", @"Music and video volume");
  objc_msgSend(self->_settingsCard, "addSubview:", self->_settingsMediaVolume);
  objc_msgSend(self, "settingsLabel:y:", @"Ringer & Alarm", 1119092736);
  v50 = objc_msgSend(self, "sliderWithFrame:action:", 1096810496, 1121714176, v48, 1106247680, "settingsVolumeChanged:");
  self->_settingsRingerVolume = v50;
  objc_msgSend(v50, "setAccessibilityLabel:", @"Ringer and alarm volume");
  objc_msgSend(self->_settingsCard, "addSubview:", self->_settingsRingerVolume);
  v51 = objc_msgSend(self, "settingsLabel:y:", @"Alarms share the ringer volume on iOS 6.", 1125384192);
  v52 = objc_msgSend([UIFont class], "systemFontOfSize:", 1092616192);
  objc_msgSend(v51, "setFont:", v52);
  v53 = self;
  objc_msgSend(self, "refreshExpandedSettings");
LABEL_52:
  objc_msgSend(v53->_settingsBackdrop, "setHidden:", 0);
  objc_msgSend(v53->_settingsBackdrop, "setUserInteractionEnabled:", 1);
  objc_msgSend(v53->_panel, "bringSubviewToFront:", v53->_settingsBackdrop);
  objc_msgSend(v53->_panel, "bringSubviewToFront:", v53->_brightnessRow);
  objc_msgSend(v53->_panel, "bringSubviewToFront:", v53->_volumeRow);
  objc_msgSend(v53->_panel, "bringSubviewToFront:", v53->_topBar);
  if ( v53->_appDrawerBackdrop != NULL )
    objc_msgSend(v53->_panel, "bringSubviewToFront:", v53->_appDrawerBackdrop);
  if ( v53->_torchLevelRowShown != 0 )
    objc_msgSend(v53->_panel, "bringSubviewToFront:", v53->_torchLevelRow);
  objc_msgSend(v53->_mediaContainer, "setUserInteractionEnabled:", 0);
  objc_msgSend(v53->_bottomBar, "setUserInteractionEnabled:", 0);
  objc_msgSend(v53->_settingsCard, "setAlpha:", 0);
  v72 = CGAffineTransformMakeTranslation(0.0, -6.0);
  objc_msgSend(v53->_settingsCard, "setTransform:", v72.a, v72.b, v72.c, v72.d, v72.tx, v72.ty);
  v71[2] = 0;
  v71[3] = sub_19A80;
  v71[4] = &dword_28300;
  v71[5] = v53;
  v71[0] = _NSConcreteStackBlock;
  v71[1] = -1040187392;
  objc_msgSend([UIView class], "animateWithDuration:delay:options:animations:completion:", -1717986918, 1070176665, 0, 0, 6, v71, 0);
}

- (id)appDrawerIdentifiers {
  long long v2; 
  long long v3; 
  long long v4; 
  long long v5; 
  long long v6; 
  long long v7; 
  long long v8; 
  long long v9; 
  id v10; 
  id v11; 
  id v12; 
  id v13; 
  id v14; 
  id v16; 
  id obj; 
  int v18; 
  id v19; 
  void *i; 
  Class Class; 
  id v22; 
  id v23; 
  long long v24; 
  long long v25; 
  long long v26; 
  long long v27; 
  uint8_t v28[64]; 
  long long v29; 
  long long v30; 
  long long v31; 
  long long v32; 
  long long v33; 
  long long v34; 
  long long v35; 
  long long v36; 

  v29 = v2;
  v30 = v3;
  v31 = v4;
  v32 = v5;
  v33 = v6;
  v34 = v7;
  v35 = v8;
  v36 = v9;
  Class = objc_getClass("SBAppSwitcherModel");
  if ( cs_responds(Class, "sharedInstance") != NULL )
    v10 = objc_msgSend(Class, "performSelector:", @selector(sharedInstance));
  else
    v10 = NULL;
  v22 = v10;
  if ( cs_responds(v10, "identifiers") == NULL )
    return NULL;
  v11 = objc_msgSend(v22, "performSelector:", @selector(identifiers));
  v12 = objc_msgSend(v11, "copy");
  obj = objc_msgSend(v12, "autorelease");
  v16 = objc_msgSend([NSMutableArray class], "array");
  v24 = 0;
  v25 = 0;
  v26 = 0;
  v27 = 0;
  v19 = objc_msgSend(obj, "countByEnumeratingWithState:objects:count:", &v24, v28, 16);
  if ( v19 != NULL )
  {
    v18 = *(uint32_t *)v25;
    do
    {
      for ( i = NULL; i != v19; i = (char *)i + 1 )
      {
        if ( *(uint32_t *)v25 != v18 )
          objc_enumerationMutation(obj);
        v23 = *(id *)(cs_hidword(v24) + 4 * (uint32_t)i);
        v13 = objc_msgSend([NSString class], "class");
        if ( objc_msgSend(v23, "isKindOfClass:", v13) == NULL || v23 == NULL )
        {
          if ( objc_msgSend(v23, "respondsToSelector:", @selector(displayIdentifier)) != NULL )
            v23 = objc_msgSend(v23, "performSelector:", @selector(displayIdentifier));
          else
            v23 = NULL;
        }
        v14 = objc_msgSend([NSString class], "class");
        if ( objc_msgSend(v23, "isKindOfClass:", v14) != NULL
          && !sub_19E6C(v23, NULL)
          && objc_msgSend(v16, "containsObject:", v23) == NULL )
        {
          objc_msgSend(v16, "addObject:", v23);
        }
      }
      v19 = objc_msgSend(obj, "countByEnumeratingWithState:objects:count:", &v24, v28, 16);
    }
    while ( v19 != NULL );
  }
  return v16;
}

- (id)appDrawerApplication:(id)a3 {
  id v3; 
  Class Class; 
  id v8; 

  Class = objc_getClass("SBApplicationController");
  if ( cs_responds(Class, "sharedInstance") != NULL )
    v3 = objc_msgSend(Class, "performSelector:", @selector(sharedInstance));
  else
    v3 = NULL;
  v8 = v3;
  if ( cs_responds(v3, "applicationWithDisplayIdentifier:") != NULL )
    return objc_msgSend(v8, "performSelector:withObject:", "applicationWithDisplayIdentifier:", a3);
  else
    return NULL;
}

- (BOOL)appDrawerCloseIdentifier:(id)a3 manual:(BOOL)a4 {
  id v6; 
  id v9; 
  id v10; 
  SEL v11; 
  const char *v12; 
  id v13; 
  SEL v14; 
  id v15; 
  Class Class; 
  id v17; 
  id v18; 
  const char *v19; 
  SEL v20; 

  if ( a4 != 0 )
    v6 = NULL;
  else
    v6 = sub_146EE();
  if ( !sub_19E6C(a3, v6) )
  {
    Class = objc_getClass("SBAppSwitcherModel");
    v9 = cs_responds(Class, "sharedInstance") != NULL
       ? objc_msgSend(Class, "performSelector:", @selector(sharedInstance))
       : NULL;
    v17 = v9;
    if ( objc_msgSend(v9, "respondsToSelector:", @selector(identifiers)) != NULL )
    {
      v10 = objc_msgSend(self, "appDrawerIdentifiers");
      if ( v10 != NULL )
      {
        if ( objc_msgSend(v10, "containsObject:", a3) == NULL )
          return 1;
        v15 = objc_msgSend(self, "appDrawerApplication:", a3);
        v13 = objc_getClass("SBAppSwitcherController");
        if ( objc_msgSend(v13, "respondsToSelector:", @selector(sharedInstance)) != NULL )
          v18 = objc_msgSend(v13, "performSelector:", @selector(sharedInstance));
        else
          v18 = NULL;
        v11 = @selector(_removeApplicationFromRecents:);
        if ( v15 != NULL )
        {
          v14 = v11;
          if ( objc_msgSend(v18, "respondsToSelector:", v11) != NULL )
          {
            objc_msgSend(v18, "performSelector:withObject:", v14, v15);
LABEL_21:
            v19 = "pid";
            if ( cs_responds(v15, "pid") != NULL
              || (v19 = "processIdentifier", cs_responds(v15, "processIdentifier") != NULL) )
            {
              v12 = (const char *)objc_msgSend(v15, v19);
              if ( (int)v12 >= 2 )
              {
                v20 = v12;
                if ( v12 != (const char *)getpid() )
                  kill((pid_t)v20, 9);
              }
            }
            return 1;
          }
        }
        if ( cs_responds(v17, "remove:") != NULL )
        {
          objc_msgSend(v17, "performSelector:withObject:", @selector(remove:), a3);
          goto LABEL_21;
        }
      }
    }
  }
  return 0;
}

- (void)layoutAppDrawerButtons {
  CGFloat x = 6.0f;
  for (UIButton *button in _appDrawerButtons) {
    button.frame = CGRectMake(x, 0.0f, 42.0f, 42.0f);
    x += 44.0f;
  }
  CGFloat viewport = _appDrawerScroll.bounds.size.width;
  CGFloat width = fmaxf(viewport, x + 4.0f);
  _appDrawerScroll.contentSize = CGSizeMake(width, 42.0f);
  CGFloat offset = _appDrawerScroll.contentOffset.x;
  _appDrawerScroll.contentOffset = CGPointMake(fminf(fmaxf(offset, 0.0f), width - viewport), 0.0f);
  return;
}

- (void)setAppDrawerLayoutExpanded:(BOOL)expanded {
  CGFloat offset = expanded ? flt_1A680 : flt_1A684;
  CGFloat delta = offset - _appDrawerLayoutOffset;
  _appDrawerLayoutOffset = offset;
  if (fabsf(delta) >= 0.01f) {
    CGPoint center = _brightnessRow.center;
    _brightnessRow.center = CGPointMake(center.x, center.y + delta);
    center = _volumeRow.center;
    _volumeRow.center = CGPointMake(center.x, center.y + delta);
    center = _mediaContainer.center;
    _mediaContainer.center = CGPointMake(center.x, center.y + delta * 0.5f);
  }
  [self updateAdaptivePanelHeightAnimated:NO];
  return;
}

- (void)updateAppDrawerVisibilityAnimated:(BOOL)animated {
  BOOL visible = [_appDrawerButtons count] != 0;
  UIView *backdrop = _appDrawerBackdrop;
  backdrop.userInteractionEnabled = visible;
  if (visible)
    backdrop.hidden = NO;
  void (^changes)(void) = ^{
    [self setAppDrawerLayoutExpanded:visible];
    backdrop.alpha = visible ? 1.0f : 0.0f;
  };
  if (animated) {
    [UIView animateWithDuration:0.19 delay:0.0 options:UIViewAnimationOptionBeginFromCurrentState
      animations:changes completion:^(BOOL finished) {
        if (finished && backdrop == _appDrawerBackdrop)
          backdrop.hidden = [_appDrawerButtons count] == 0;
      }];
  } else {
    changes();
    backdrop.hidden = !visible;
  }
  return;
}

- (void)finishAppDrawerBatch {
  NSArray *appDrawerQueue; 
  NSMutableArray *appDrawerButtons; 
  id v5; 
  CFStringRef v6; 
  id v7; 

  appDrawerQueue = self->_appDrawerQueue;
  self->_appDrawerBusy = 0;
  objc_msgSend(appDrawerQueue, "release");
  appDrawerButtons = self->_appDrawerButtons;
  self->_appDrawerQueue = NULL;
  v5 = objc_msgSend(appDrawerButtons, "count");
  v6 = @"Hold an icon to close it";
  if ( v5 == NULL )
    v6 = @"No recent apps";
  objc_msgSend(self->_appDrawerCaption, "setText:", v6);
  v7 = objc_msgSend(self->_appDrawerButtons, "count");
  objc_msgSend(self->_appDrawerCaption, "setHidden:", v7 != NULL);
  objc_msgSend(self, "refreshCloseAppsButton");
  objc_msgSend(self, "updateAppDrawerVisibilityAnimated:", self->_open);
}

- (void)animateAppDrawerRemoval:(UIView *)view serial:(unsigned int)serial direction:(float)direction completion:(void (^)(void))completion {
  [UIView animateWithDuration:0.14 delay:0.0 options:0 animations:^{
    view.alpha = 0.0f;
    view.transform = CGAffineTransformConcat(CGAffineTransformMakeTranslation(0.0f, direction * 50.0f),
                                              CGAffineTransformMakeScale(0.35f, 0.35f));
  } completion:^(BOOL finished) {
    if (serial != _appDrawerSerial || !_appDrawerBackdrop)
      return;
    [view removeFromSuperview];
    [_appDrawerButtons removeObject:view];
    [UIView animateWithDuration:0.12 delay:0.0 options:UIViewAnimationOptionAllowUserInteraction
      animations:^{ [self layoutAppDrawerButtons]; } completion:^(BOOL laidOut) {
        if (serial == _appDrawerSerial && _appDrawerBackdrop && completion)
          completion();
      }];
  }];
}

- (void)runAppDrawerBatchAtIndex:(unsigned int)a3 serial:(unsigned int)a4 {
  long long v4; 
  long long v5; 
  CSController *v6; 
  unsigned int v7; 
  id v8; 
  id v9; 
  int v10; 
  int v11; 
  void *v12; 
  id v13; 
  dispatch_time_t v14; 
  CSController *v16; 
  unsigned int v17; 
  NSMutableArray *obj; 
  id v19; 
  uint32_t block[10]; 
  long long v21; 
  long long v22; 
  long long v23; 
  long long v24; 
  uint8_t v25[64]; 
  long long v26; 
  long long v27; 

  v26 = v4;
  v27 = v5;
  v6 = self;
  if ( self->_appDrawerSerial == a4 && self->_appDrawerBackdrop != NULL && self->_open != 0 )
  {
    v7 = a3;
    if ( objc_msgSend(self->_appDrawerQueue, "count") > a3 )
    {
      v16 = v6;
      do
      {
        v19 = objc_msgSend(v6->_appDrawerQueue, "objectAtIndex:", v7);
        obj = v6->_appDrawerButtons;
        v21 = 0;
        v22 = 0;
        v23 = 0;
        v24 = 0;
        v8 = objc_msgSend(obj, "countByEnumeratingWithState:objects:count:", &v21, v25, 16);
        v17 = v7 + 1;
        if ( v8 != NULL )
        {
          v9 = v8;
          v10 = *(uint32_t *)v22;
LABEL_8:
          v11 = 0;
          while ( 1 )
          {
            if ( *(uint32_t *)v22 != v10 )
              objc_enumerationMutation(obj);
            v12 = *(void **)(cs_hidword(v21) + 4 * v11);
            v13 = objc_msgSend(v12, "accessibilityIdentifier");
            if ( objc_msgSend(v13, "isEqualToString:", v19) != NULL )
              break;
            if ( v9 == (id)++v11 )
            {
              v6 = v16;
              v9 = objc_msgSend(obj, "countByEnumeratingWithState:objects:count:", &v21, v25, 16);
              if ( v9 != NULL )
                goto LABEL_8;
              goto LABEL_17;
            }
          }
          v6 = v16;
          if ( v12 != NULL
            && objc_msgSend(v16, "appDrawerCloseIdentifier:manual:", v19, 0) != 0 )
          {
            v14 = dispatch_time(0, 80000000);
            block[2] = 0;
            block[3] = sub_1AE66;
            block[8] = a4;
            block[1] = -1040187392;
            block[9] = v7 + 1;
            block[6] = v19;
            block[0] = _NSConcreteStackBlock;
            block[4] = &dword_284D8;
            block[7] = v12;
            block[5] = v16;
            dispatch_after(v14, &_dispatch_main_q, (dispatch_block_t)block);
            return;
          }
        }
LABEL_17:
        ++v7;
      }
      while ( v17 < objc_msgSend(v6->_appDrawerQueue, "count") );
    }
    objc_msgSend(v6, "finishAppDrawerBatch");
  }
}

- (void)appDrawerIconPressed:(id)a3 {
  id v5; 
  id v6; 
  id v7; 
  dispatch_time_t v8; 
  uint32_t v9[7]; 

  objc_msgSend(self, "keepAwake");
  if ( self->_appDrawerBusy == 0 && self->_appDrawerBackdrop != NULL && self->_open != 0 )
  {
    v5 = objc_msgSend(a3, "accessibilityIdentifier");
    v6 = objc_msgSend(v5, "copy");
    v7 = objc_msgSend(v6, "autorelease");
    if ( !sub_19E6C(v7, NULL) )
    {
      objc_msgSend(self, "closeAnimated:", 0);
      if ( sub_EA54() != 0 )
      {
        sub_179C6();
        v8 = dispatch_time(0, 350000000);
        v9[4] = &dword_28414;
        v9[5] = self;
        v9[0] = _NSConcreteStackBlock;
        v9[1] = -1040187392;
        v9[6] = v7;
        v9[2] = 0;
        v9[3] = sub_1B0A6;
        dispatch_after(v8, &_dispatch_main_q, (dispatch_block_t)v9);
      }
      else
      {
        objc_msgSend(self, "launchShortcutIdentifierWhenUnlocked:remainingChecks:", v7, 0);
      }
    }
  }
}

- (void)closeAppDrawerButton:(id)a3 direction:(float)a4 {
  id v7; 
  unsigned int appDrawerSerial; 
  dispatch_time_t v9; 
  float block[10]; 
  uint32_t v11[6]; 

  if ( a3 != NULL && self->_open != 0 )
  {
    objc_msgSend(self, "keepAwake");
    if ( self->_appDrawerBusy != 0 || self->_appDrawerBackdrop == NULL )
    {
      objc_msgSend(a3, "setTransform:", CGAffineTransformIdentity.a, CGAffineTransformIdentity.b, CGAffineTransformIdentity.c, CGAffineTransformIdentity.d, CGAffineTransformIdentity.tx, CGAffineTransformIdentity.ty);
      objc_msgSend(a3, "setAlpha:", 1065353216);
    }
    else
    {
      v7 = objc_msgSend(a3, "accessibilityIdentifier");
      appDrawerSerial = self->_appDrawerSerial;
      if ( objc_msgSend(self, "appDrawerCloseIdentifier:manual:", v7, 1) != 0 )
      {
        self->_appDrawerBusy = 1;
        v9 = dispatch_time(0, 80000000);
        cs_lodword(block[4]) = &dword_284D8;
        cs_lodword(block[0]) = _NSConcreteStackBlock;
        block[1] = -32.0;
        cs_lodword(block[8]) = appDrawerSerial;
        block[2] = 0.0;
        cs_lodword(block[3]) = sub_1B2F0;
        block[9] = a4;
        cs_lodword(block[7]) = a3;
        cs_lodword(block[5]) = self;
        cs_lodword(block[6]) = v7;
        dispatch_after(v9, &_dispatch_main_q, (dispatch_block_t)block);
      }
      else
      {
        objc_msgSend(self->_appDrawerCaption, "setText:", @"Could not close. Tap to retry.");
        v11[5] = a3;
        v11[3] = sub_1B28C;
        v11[4] = &dword_28300;
        v11[2] = 0;
        v11[0] = _NSConcreteStackBlock;
        v11[1] = -1040187392;
        objc_msgSend([UIView class], "animateWithDuration:animations:", 1202590843, 1069841121, v11);
      }
    }
  }
}

- (void)appDrawerIconHeld:(id)a3 {
  id v5; 
  id v6; 
  id v7; 

  if ( objc_msgSend(a3, "state") == 1 )
  {
    v5 = objc_msgSend(a3, "view");
    v6 = objc_msgSend([UIButton class], "class");
    if ( objc_msgSend(v5, "isKindOfClass:", v6) != NULL )
    {
      v7 = objc_msgSend(a3, "view");
      objc_msgSend(self, "closeAppDrawerButton:direction:", v7, -1082130432);
    }
  }
}

- (void)appDrawerIconSwiped:(id)a3 {
  long long v3; 
  long long v4; 
  long long v5; 
  long long v6; 
  id v9; 
  id v10; 
  id v11; 
  float v12; 
  float v13; 
  CGFloat v14; 
  float v15; 
  float v16; 
  float v17; 
  float v18; 
  uint32_t v19[6]; 
  uint8_t v20[4]; 
  CGAffineTransform v21; 
  int v22; 
  float v23; 
  long long v24; 
  long long v25; 
  long long v26; 
  long long v27; 

  v24 = v3;
  v25 = v4;
  v26 = v5;
  v27 = v6;
  v9 = objc_msgSend(a3, "view");
  v10 = objc_msgSend([UIButton class], "class");
  if ( objc_msgSend(v9, "isKindOfClass:", v10) != NULL )
  {
    v11 = objc_msgSend(a3, "view");
    if ( a3 != NULL )
    {
      objc_msgSend_stret(&v22, a3, "translationInView:", self->_appDrawerScroll);
    }
    else
    {
      v22 = 0;
      v23 = 0.0;
    }
    if ( objc_msgSend(a3, "state") == 2 )
    {
      v12 = v23;
      v13 = v23;
      if ( v23 > 32.0 )
        v13 = 32.0;
      v14 = -32.0;
      if ( v13 > -32.0 )
        v14 = v13;
      v21 = CGAffineTransformMakeTranslation(0.0, v14);
      objc_msgSend(v11, "setTransform:", v21.a, v21.b, v21.c, v21.d, v21.tx, v21.ty);
      v15 = fabsf(v12) / 110.0;
      v16 = 0.29090908f;
      if ( v12 > 32.0 )
        v15 = 0.29090908f;
      if ( v13 > -32.0 )
        v16 = v15;
      if ( v16 > 0.3f )
        v16 = 0.3f;
      objc_msgSend(v11, "setAlpha:", (float)(1.0 - v16));
      objc_msgSend(self, "keepAwake");
    }
    else if ( objc_msgSend(a3, "state") == 3
           || objc_msgSend(a3, "state") == 0
           || objc_msgSend(a3, "state") == 1 )
    {
      if ( a3 != NULL )
        objc_msgSend_stret(v20, a3, "velocityInView:", self->_appDrawerScroll);
      if ( objc_msgSend(a3, "state") == 3
        && ((v17 = fabsf(v23)) >= 28.0 || v17 >= 14.0) )
      {
        v18 = -1.0;
        if ( v23 >= 0.0 )
          v18 = 1.0;
        objc_msgSend(self, "closeAppDrawerButton:direction:", v11, v18);
      }
      else
      {
        v19[3] = sub_1B7F4;
        v19[4] = &dword_28300;
        v19[5] = v11;
        v19[2] = 0;
        v19[0] = _NSConcreteStackBlock;
        v19[1] = -1040187392;
        objc_msgSend([UIView class], "animateWithDuration:animations:", 1202590843, 1069841121, v19);
      }
    }
  }
}

- (void)cancelAppDrawerClosing {
  NSArray *appDrawerQueue; 
  unsigned int v4; 

  appDrawerQueue = self->_appDrawerQueue;
  v4 = self->_appDrawerSerial + 1;
  self->_appDrawerBusy = 0;
  self->_appDrawerSerial = v4;
  objc_msgSend(appDrawerQueue, "release");
  self->_appDrawerQueue = NULL;
}

- (void)closeAllFromAppDrawer {
  id v3; 
  NSArray *v4; 
  unsigned int v5; 
  dispatch_time_t v6; 
  Block_layout_1B95A v7; 
  unsigned int v8; 

  objc_msgSend(self, "keepAwake");
  if ( self->_open != 0 && self->_appDrawerBusy == 0 )
  {
    objc_msgSend(self, "dismissExpandedSettingsAnimated:", 0);
    objc_msgSend(self, "showAppCloseDrawer");
    v3 = objc_msgSend(self, "appDrawerIdentifiers");
    v4 = (NSArray *)objc_msgSend(v3, "copy");
    self->_appDrawerQueue = v4;
    if ( v4 != NULL )
    {
      v5 = self->_appDrawerSerial + 1;
      self->_appDrawerBusy = 1;
      self->_appDrawerSerial = v5;
      v6 = dispatch_time(0, 100000000);
      v8 = v5;
      v7.isa = _NSConcreteStackBlock;
      v7.flags = -1040187392;
      v7.descriptor = &stru_282E8;
      v7.lvar1 = self;
      v7.reserved = 0;
      v7.invoke = sub_1B976;
      dispatch_after(v6, &_dispatch_main_q, (dispatch_block_t)&v7);
    }
  }
}

- (void)showAppCloseDrawer {
  if (!_panel || _appDrawerBusy)
    return;

  [self cancelAppDrawerClosing];
  [_appDrawerBackdrop removeFromSuperview];
  [_appDrawerButtons release];
  _appDrawerButtons = [[NSMutableArray alloc] init];

  NSArray *identifiers = [self appDrawerIdentifiers];
  CGFloat width = _panel.bounds.size.width - 14.0f;
  CGRect frame = CGRectMake(7.0f, CGRectGetMaxY(_topBar.frame) + 4.0f, width, 42.0f);
  _appDrawerBackdrop = [[[UIView alloc] initWithFrame:frame] autorelease];
  _appDrawerBackdrop.autoresizingMask = UIViewAutoresizingFlexibleWidth;
  [_panel addSubview:_appDrawerBackdrop];

  _appDrawerCard = [[[CSInsetView alloc] initWithFrame:_appDrawerBackdrop.bounds] autorelease];
  _appDrawerCard.layer.cornerRadius = 8.0f;
  _appDrawerCard.backgroundColor = [UIColor clearColor];
  _appDrawerCard.opaque = NO;
  _appDrawerCard.clipsToBounds = YES;
  [_appDrawerBackdrop addSubview:_appDrawerCard];

  _appDrawerScroll = [[[CSToggleScrollView alloc] initWithFrame:_appDrawerCard.bounds] autorelease];
  _appDrawerScroll.delaysContentTouches = NO;
  _appDrawerScroll.canCancelContentTouches = YES;
  _appDrawerScroll.alwaysBounceHorizontal = YES;
  _appDrawerScroll.showsHorizontalScrollIndicator = NO;
  _appDrawerScroll.showsVerticalScrollIndicator = NO;
  [_appDrawerCard addSubview:_appDrawerScroll];

  _appDrawerCaption = [[[UILabel alloc] initWithFrame:CGRectInset(_appDrawerCard.bounds, 5.0f, 0.0f)] autorelease];
  _appDrawerCaption.font = [UIFont systemFontOfSize:10.0f];
  _appDrawerCaption.textAlignment = UITextAlignmentCenter;
  _appDrawerCaption.textColor = [UIColor colorWithWhite:1.0f alpha:0.8f];
  _appDrawerCaption.backgroundColor = [UIColor clearColor];
  _appDrawerCaption.text = identifiers ? @"No recent apps" : @"Apps unavailable";
  _appDrawerCaption.hidden = [identifiers count] != 0;
  [_appDrawerCard addSubview:_appDrawerCaption];

  Class iconModelClass = objc_getClass("SBIconModel");
  id model = [iconModelClass respondsToSelector:@selector(sharedInstance)]
    ? [iconModelClass performSelector:@selector(sharedInstance)] : nil;
  if (!model) {
    Class controllerClass = objc_getClass("SBIconController");
    id controller = [controllerClass respondsToSelector:@selector(sharedInstance)]
      ? [controllerClass performSelector:@selector(sharedInstance)] : nil;
    if ([controller respondsToSelector:@selector(model)])
      model = [controller performSelector:@selector(model)];
  }
  SEL lookup = @selector(applicationIconForDisplayIdentifier:);
  SEL imageSelector = @selector(getIconImage:);
  for (NSString *identifier in identifiers) {
    id app = [self appDrawerApplication:identifier];
    NSString *path = sub_1D154((uintptr_t)app);
    NSDictionary *info = [[NSBundle bundleWithPath:path ?: @""] infoDictionary];
    id name = [info objectForKey:@"CFBundleDisplayName"];
    if (![name isKindOfClass:[NSString class]] || ![name length])
      name = [info objectForKey:@"CFBundleName"];
    if (![name isKindOfClass:[NSString class]] || ![name length])
      name = identifier;

    id icon = [model respondsToSelector:lookup] ? [model performSelector:lookup withObject:identifier] : nil;
    UIImage *image = [icon respondsToSelector:imageSelector]
      ? ((id (*)(id, SEL, int))objc_msgSend)(icon, imageSelector, 0) : nil;
    if (![image isKindOfClass:[UIImage class]])
      image = sub_1E73E(path);

    UIGraphicsBeginImageContextWithOptions(CGSizeMake(42.0f, 42.0f), NO, 0.0f);
    CGRect iconBounds = CGRectMake(0.0f, 0.0f, 42.0f, 42.0f);
    [[UIBezierPath bezierPathWithRoundedRect:iconBounds cornerRadius:8.0f] addClip];
    if (image) {
      [image drawInRect:iconBounds];
    } else {
      [[UIColor grayColor] setFill];
      UIRectFill(iconBounds);
      [[UIColor whiteColor] setFill];
      NSRange first = [name rangeOfComposedCharacterSequenceAtIndex:0];
      [[name substringWithRange:first] drawInRect:CGRectInset(iconBounds, 0.0f, 4.0f)
        withFont:[UIFont boldSystemFontOfSize:24.0f] lineBreakMode:UILineBreakModeClip alignment:UITextAlignmentCenter];
    }

    UIButton *button = [UIButton buttonWithType:UIButtonTypeCustom];
    [button setImage:UIGraphicsGetImageFromCurrentImageContext() forState:UIControlStateNormal];
    UIGraphicsEndImageContext();
    button.accessibilityIdentifier = identifier;
    button.accessibilityLabel = [@"Open " stringByAppendingString:name];
    button.accessibilityHint = @"Swipe or hold to close";
    [button addTarget:self action:@selector(appDrawerIconPressed:) forControlEvents:UIControlEventTouchUpInside];
    UILongPressGestureRecognizer *hold = [[UILongPressGestureRecognizer alloc]
      initWithTarget:self action:@selector(appDrawerIconHeld:)];
    hold.minimumPressDuration = 0.5;
    hold.allowableMovement = 12.0f;
    [button addGestureRecognizer:hold];
    [hold release];
    UIPanGestureRecognizer *swipe = [[UIPanGestureRecognizer alloc]
      initWithTarget:self action:@selector(appDrawerIconSwiped:)];
    swipe.delegate = (id<UIGestureRecognizerDelegate>)self;
    swipe.maximumNumberOfTouches = 1;
    objc_setAssociatedObject(swipe, &byte_2BEE9, @YES, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [button addGestureRecognizer:swipe];
    [_appDrawerScroll.panGestureRecognizer requireGestureRecognizerToFail:swipe];
    [swipe release];
    [_appDrawerButtons addObject:button];
    [_appDrawerScroll addSubview:button];
  }
  [self layoutAppDrawerButtons];
  [self updateAppDrawerVisibilityAnimated:NO];
  return;
}

+ (id)shared {
  id result; 
  CSController *v3; 

  result = (id)dword_2BED4;
  if ( dword_2BED4 == 0 )
  {
    v3 = objc_msgSend([CSController class], "alloc");
    result = objc_msgSend(v3, "init");
    dword_2BED4 = (int)result;
  }
  return result;
}

- (void)brightnessTrackingEnded:(id)a3 {
  [self endBrightnessTransaction];
  [self offerExtraDimmingIfNeeded];
}

@end

@implementation CSAppSide

- (void)install {
  int *p_token; 
  NSNotificationCenter *v4; 
  NSNotificationCenter *v5; 
  NSNotificationCenter *v6; 
  NSNotificationCenter *v7; 
  NSNotificationCenter *v8; 
  NSNotificationCenter *v9; 

  if ( self->_installed != 0 )
  {
    p_token = &self->_token;
    if ( self->_token <= -1 && notify_register_check("com.controlsix.ios6/drag", &self->_token) != 0 )
      *p_token = -1;
    objc_msgSend(self, "attachToApplicationWindows");
  }
  else if ( objc_msgSend([UIApplication class], "sharedApplication") != NULL )
  {
    self->_token = -1;
    if ( notify_register_check("com.controlsix.ios6/drag", &self->_token) != 0 )
      self->_token = -1;
    self->_installed = 1;
    objc_msgSend(self, "attachToApplicationWindows");
    v4 = objc_msgSend([NSNotificationCenter class], "defaultCenter");
    objc_msgSend(v4, "addObserver:selector:name:object:", self, @selector(reassert:), UIApplicationDidBecomeActiveNotification, 0);
    v5 = objc_msgSend([NSNotificationCenter class], "defaultCenter");
    objc_msgSend(v5, "addObserver:selector:name:object:", self, @selector(reassert:), UIWindowDidBecomeVisibleNotification, 0);
    v6 = objc_msgSend([NSNotificationCenter class], "defaultCenter");
    objc_msgSend(v6, "addObserver:selector:name:object:", self, @selector(reassert:), UIWindowDidBecomeKeyNotification, 0);
    v7 = objc_msgSend([NSNotificationCenter class], "defaultCenter");
    objc_msgSend(v7, "addObserver:selector:name:object:", self, @selector(applicationLeftForeground:), UIApplicationDidEnterBackgroundNotification, 0);
    v8 = objc_msgSend([NSNotificationCenter class], "defaultCenter");
    objc_msgSend(v8, "addObserver:selector:name:object:", self, @selector(applicationLeftForeground:), UIApplicationWillTerminateNotification, 0);
    v9 = objc_msgSend([NSNotificationCenter class], "defaultCenter");
    objc_msgSend(v9, "addObserver:selector:name:object:", self, @selector(sourceWindowHidden:), UIWindowDidBecomeHiddenNotification, 0);
  }
}

- (void)attachToApplicationWindows {
  for (UIWindow *window in [[UIApplication sharedApplication] windows]) {
    if (objc_getAssociatedObject(window, &byte_2BEE8))
      continue;

    CSEdgePanGestureRecognizer *pan = [[CSEdgePanGestureRecognizer alloc]
      initWithTarget:self action:@selector(handleDrag:)];
    pan.cancelsTouchesInView = YES;
    pan.delaysTouchesBegan = YES;
    pan.maximumNumberOfTouches = 1;
    pan.delegate = (id<UIGestureRecognizerDelegate>)self;
    [window addGestureRecognizer:pan];
    objc_setAssociatedObject(window, &byte_2BEE8, pan, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
    [pan release];
  }
}

- (void)reassert:(id)a3 {
  objc_msgSend(self, "attachToApplicationWindows");
}

- (BOOL)gestureRecognizer:(id)a3 shouldReceiveTouch:(id)a4 {
  UIApplication *v6; 
  UIApplication *v7; 

  if ( self->_dragActive != 0 )
    return self->_activePan == a3;
  if ( self->_token >= 0 )
  {
    v6 = objc_msgSend([UIApplication class], "sharedApplication");
    if ( [(UIApplication *)v6 statusBarOrientation] == UIInterfaceOrientationPortrait )
    {
      v7 = objc_msgSend([UIApplication class], "sharedApplication");
      if ( objc_msgSend(v7, "applicationState") == UIApplicationStateActive )
        return sub_E4CC(a4, 0, 1);
    }
  }
  return 0;
}

- (BOOL)gestureRecognizerShouldBegin:(id)a3 {
  UIApplication *v4; 

  v4 = objc_msgSend([UIApplication class], "sharedApplication");
  if ( (char *)objc_msgSend(v4, "statusBarOrientation") == 1 )
    return (unsigned char)objc_msgSend(a3, "hasUpwardIntent");
  else
    return 0;
}

- (BOOL)gestureRecognizer:(id)a3 shouldRecognizeSimultaneouslyWithGestureRecognizer:(id)a4 {
  return 0;
}

- (void)stopDragTransport {
  CADisplayLink *dragDisplayLink; 
  UIPanGestureRecognizer *activePan; 

  dragDisplayLink = self->_dragDisplayLink;
  self->_dragActive = 0;
  self->_dragDirty = 0;
  objc_msgSend(dragDisplayLink, "invalidate");
  objc_msgSend(self->_dragDisplayLink, "release");
  activePan = self->_activePan;
  self->_dragDisplayLink = NULL;
  objc_msgSend(activePan, "release");
  self->_activePan = NULL;
}

- (void)sendDragPhase:(int)phase velocity:(float)velocity {
  if (!_dragActive || _token < 0)
    return;

  CGFloat offset = isfinite(_offset) ? fminf(65535.0f, fmaxf(0.0f, _offset)) : 0.0f;
  uint32_t whole = (uint32_t)offset;
  uint32_t fraction = _dragSession ? (uint32_t)((offset - whole) * 4.0f) : 0;
  uint32_t sequence = ++_dragSequence & 0x3ff;
  uint32_t flags = (uint32_t)(phase & 3) << 16;
  if (phase == 3 && velocity < -500.0f)
    flags |= 1U << 18;
  if (phase == 3 && velocity > 500.0f)
    flags |= 1U << 19;
  uint64_t state = ((uint64_t)_dragSession << 32) | (sequence << 22) |
    (fraction << 20) | flags | whole;
  if (notify_set_state(_token, state) || notify_post("com.controlsix.ios6/drag")) {
    [self stopDragTransport];
    return;
  }
  _lastDragSendAt = CACurrentMediaTime();
  _dragDirty = NO;
}

- (void)cancelDragTransport {
  [self sendDragPhase:0 velocity:0.0f];
  objc_msgSend(self, "stopDragTransport");
}

- (void)applicationLeftForeground:(id)a3 {
  objc_msgSend(self, "cancelDragTransport");
}

- (void)sourceWindowHidden:(id)a3 {
  id v4; 

  if ( self->_dragActive != 0 )
  {
    v4 = objc_msgSend(a3, "object");
    if ( v4 == objc_msgSend(self->_activePan, "view") )
      objc_msgSend(self, "cancelDragTransport");
  }
}

- (void)dragFrame:(id)a3 {
  id v4; 
  UIApplication *v5; 

  if ( self->_dragActive != 0 )
  {
    if ( objc_msgSend(self->_activePan, "view") != NULL
      && (v4 = objc_msgSend(self->_activePan, "view"), objc_msgSend(v4, "isHidden") == NULL)
      && (v5 = objc_msgSend([UIApplication class], "sharedApplication"),
          [(UIApplication *)v5 statusBarOrientation] == UIInterfaceOrientationPortrait)
      && (objc_msgSend(self->_activePan, "state") == 1
       || objc_msgSend(self->_activePan, "state") == 2) )
    {
      if ( self->_dragDirty != 0 || CACurrentMediaTime() - self->_lastDragSendAt >= 0.3 )
        [self sendDragPhase:2 velocity:0.0f];
    }
    else
    {
      objc_msgSend(self, "cancelDragTransport");
    }
  }
}

- (void)handleDrag:(CSEdgePanGestureRecognizer *)pan {
  if ([UIApplication sharedApplication].statusBarOrientation != UIInterfaceOrientationPortrait) {
    [self cancelDragTransport];
    return;
  }
  if (_token < 0)
    return;

  CGFloat offset = -[pan edgeDisplacement].y;
  UIGestureRecognizerState state = pan.state;
  if (state == UIGestureRecognizerStateBegan) {
    if (_dragActive)
      return;
    _offset = offset;
    _dragSession = arc4random();
    if (!_dragSession)
      _dragSession = 1;
    _dragSequence = 0;
    _dragActive = YES;
    _activePan = (UIPanGestureRecognizer *)[pan retain];
    [self sendDragPhase:1 velocity:0.0f];
    if (_dragActive) {
      _dragDisplayLink = [[CADisplayLink displayLinkWithTarget:self selector:@selector(dragFrame:)] retain];
      [_dragDisplayLink addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
    }
    return;
  }
  if (!_dragActive || (id)_activePan != pan)
    return;

  _offset = offset;
  if (state == UIGestureRecognizerStateChanged) {
    _dragDirty = YES;
  } else if (state == UIGestureRecognizerStateEnded) {
    [self sendDragPhase:3 velocity:[pan velocityInView:pan.view].y];
    [self stopDragTransport];
  } else if (state == UIGestureRecognizerStateCancelled || state == UIGestureRecognizerStateFailed) {
    [self cancelDragTransport];
  }
}

+ (id)shared {
  id result; 
  CSAppSide *v3; 

  result = (id)dword_2BEF0;
  if ( dword_2BEF0 == 0 )
  {
    v3 = objc_msgSend([CSAppSide class], "alloc");
    result = objc_msgSend(v3, "init");
    dword_2BEF0 = (int)result;
  }
  return result;
}

@end
