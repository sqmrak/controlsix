#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>
#import <QuartzCore/QuartzCore.h>

typedef struct {
	int active;
	int desired;
	double deadline;
} CSShufflePending;

typedef struct {
	unsigned int session;
	unsigned short sequence;
	int known;
	int active;
	unsigned int retired[8];
	unsigned int retiredIndex;
} CSRemoteReceiver;

@class CSMusicHelperJob;
@class CSPanelWindow;
@class CSExtraDimWindow;
@class CSEdgePanGestureRecognizer;
@class CSHomeNotificationCenter;
@class CSPanelView;
@class CSToggleScrollView;
@class CSInsetView;
@class CSController;
@class CSAppSide;

@interface CSMusicHelperJob : NSObject {
@public
	int cancelled;
	int authorized;
	int authorizationReady;
	int commitState;
	NSString * operation;
	BOOL (^authorizeBlock)(void);
	void (^completionBlock)(BOOL, int);
}
- (void)cancel;
- (BOOL)cancelBeforeCommit;
- (void)dealloc;
@end

@interface CSPanelWindow : UIWindow {
@public
}
@end

@interface CSExtraDimWindow : UIWindow {
@public
}
- (BOOL)_ignoresHitTest;
- (BOOL)_canBecomeKeyWindow;
- (id)hitTest:(CGPoint)a0 withEvent:(id)a1;
- (BOOL)pointInside:(CGPoint)a0 withEvent:(id)a1;
- (BOOL)canBecomeKeyWindow;
@end

@interface CSEdgePanGestureRecognizer : UIGestureRecognizer {
@public
	UITouch * _edgeTouch;
	CGPoint _edgeOrigin;
	CGPoint _lastSamplePoint;
	CGPoint _edgeVelocity;
	double _lastSampleTime;
	double _lastMovementTime;
	BOOL _ownsEdge;
	int _edgeDirection;
}
- (unsigned int)maximumNumberOfTouches;
- (void)setMaximumNumberOfTouches:(unsigned int)a0;
- (int)edgeDirection;
- (void)setEdgeDirection:(int)a0;
- (int)edgeIntentForDisplacement:(CGPoint)a0;
- (BOOL)edgeIsActive;
- (CGPoint)edgeDisplacement;
- (id)startingTouch;
- (BOOL)hasUpwardIntent;
- (BOOL)hasDirectionalIntent;
- (CGPoint)edgeVector:(CGPoint)a0 inView:(id)a1;
- (CGPoint)translationInView:(id)a0;
- (CGPoint)velocityInView:(id)a0;
- (void)sampleEdgeTouch;
- (void)touchesBegan:(id)a0 withEvent:(id)a1;
- (void)touchesMoved:(id)a0 withEvent:(id)a1;
- (void)touchesEnded:(id)a0 withEvent:(id)a1;
- (void)touchesCancelled:(id)a0 withEvent:(id)a1;
- (BOOL)canPreventGestureRecognizer:(id)a0;
- (BOOL)canBePreventedByGestureRecognizer:(id)a0;
- (void)reset;
- (void)dealloc;
@end

@interface CSHomeNotificationCenter : NSObject {
@public
}
- (void)attachToWindow:(id)a0;
- (BOOL)gestureRecognizer:(id)a0 shouldReceiveTouch:(id)a1;
- (BOOL)gestureRecognizerShouldBegin:(id)a0;
- (BOOL)gestureRecognizer:(id)a0 shouldRecognizeSimultaneouslyWithGestureRecognizer:(id)a1;
- (void)handleDown:(id)a0;
+ (id)shared;
@end

@interface CSPanelView : UIView {
@public
}
- (void)drawRect:(CGRect)a0;
@end

@interface CSToggleScrollView : UIScrollView {
@public
}
- (BOOL)touchesShouldCancelInContentView:(id)a0;
@end

@interface CSInsetView : UIView {
@public
}
- (void)drawRect:(CGRect)a0;
@end

@interface CSController : NSObject {
@public
	CSPanelWindow * _window;
	CSExtraDimWindow * _extraDimWindow;
	UIView * _extraDimView;
	UIView * _dimmer;
	CSPanelView * _panel;
	UISlider * _brightness;
	UISlider * _volume;
	UISlider * _positionSlider;
	UILabel * _elapsedLabel;
	UILabel * _remainingLabel;
	UIView * _mediaContainer;
	UIView * _bottomBar;
	UIView * _mediaBar;
	UIView * _positionRow;
	UIView * _brightnessRow;
	UIView * _volumeRow;
	UIView * _torchLevelRow;
	UISlider * _torchLevelSlider;
	UILabel * _torchLevelLabel;
	BOOL _torchLevelRowShown;
	int _torchSliderLevel;
	UIControl * _settingsBackdrop;
	UIView * _settingsCard;
	UISlider * _settingsMediaVolume;
	UISlider * _settingsRingerVolume;
	UISlider * _settingsDimStrength;
	UISwitch * _settingsAutoBrightness;
	UISwitch * _settingsExtraDim;
	UILabel * _settingsDimCaption;
	int _expandedSettings;
	unsigned int _settingsAnimationSerial;
	float _extraDimStrength;
	UIView * _topBar;
	CSInsetView * _topBacking;
	UIScrollView * _topScroll;
	UIView * _appDrawerBackdrop;
	UIView * _appDrawerCard;
	UIScrollView * _appDrawerScroll;
	UILabel * _appDrawerCaption;
	NSMutableArray * _appDrawerButtons;
	NSArray * _appDrawerQueue;
	unsigned int _appDrawerSerial;
	BOOL _appDrawerBusy;
	float _appDrawerLayoutOffset;
	NSTimer * _positionTimer;
	NSTimer * _backgroundPlaybackTimer;
	CSMusicHelperJob * _backgroundPlaybackJob;
	NSString * _backgroundPlaybackBundle;
	unsigned int _backgroundPlaybackSerial;
	double _backgroundPlaybackStartedAt;
	NSTimer * _extraDimScheduleTimer;
	UIButton * _mediaPlayButton;
	UIButton * _shuffleButton;
	CSShufflePending _shufflePending;
	NSString * _shuffleRequestBundleID;
	unsigned int _shuffleRequestSerial;
	unsigned int _shuffleIntentSerial;
	CSMusicHelperJob * _shuffleHelperJob;
	NSString * _shuffleCacheBundleID;
	unsigned int _shuffleCacheEpoch;
	BOOL _shuffleFingerprintValid;
	int _shuffleFingerprintMode;
	BOOL _shuffleCacheValid;
	int _shuffleCachedState;
	BOOL _shuffleWritePending;
	int _shuffleLatestDesired;
	UILabel * _mediaTitleLabel;
	UIButton * _mediaAppButton;
	UIActivityIndicatorView * _mediaLoadingIndicator;
	UIButton * _closeAppsButton;
	UIButton * _screenRecordingButton;
	CALayer * _screenRecordingDotLayer;
	UIButton * _voiceRecordingButton;
	CALayer * _voiceRecordingCapsuleLayer;
	BOOL _voiceRecordingBusy;
	NSString * _mediaAppBundleID;
	NSString * _seekBundleID;
	UIPanGestureRecognizer * _panelPan;
	NSMutableArray * _switchButtons;
	id _torchDevice;
	unsigned int _torchSleepAssertion;
	void * _brightnessTransaction;
	BOOL _fallbackTorchOn;
	BOOL _torchRequestedOn;
	unsigned int _torchRequestSerial;
	BOOL _open;
	BOOL _scrubbing;
	BOOL _awaitingSeekConfirmation;
	BOOL _showsPosition;
	BOOL _positionVisibilityInitialized;
	BOOL _showsMediaTitle;
	BOOL _mediaTitleVisibilityInitialized;
	BOOL _mediaIdleCompact;
	BOOL _remoteDragging;
	BOOL _localDragging;
	BOOL _localDragWasOpen;
	CSRemoteReceiver _remoteReceiver;
	NSTimer * _remoteWatchdog;
	double _remoteLastPacketAt;
	double _lastDragAwakeAt;
	BOOL _lockScreenAwakeActive;
	BOOL _brightnessMinimumPromptArmed;
	BOOL _extraDimPromptVisible;
	UIAlertView * _extraDimAlert;
	BOOL _extraDimEnabled;
	BOOL _reapplyingExtraDim;
	unsigned int _motionSerial;
	float _dragStart;
	float _panelHeight;
	float _playerCenterY;
	float _mediaBarExpandedHeight;
	float _mediaBarCollapsedHeight;
	double _pendingSeekTime;
	double _pendingSeekStartedAt;
}
- (CGRect)screenBounds;
- (BOOL)isOpen;
- (BOOL)hasEmbeddedTorchBoostSlider;
- (void)updateTorchLevelCaption;
- (void)torchLevelChanged:(id)a0;
- (void)torchLevelEnded:(id)a0;
- (void)refreshTorchLevelRow;
- (void)restoreRespringMediaWithAttemptsRemaining:(unsigned int)a0;
- (void)restoreRespringMediaIfNeeded;
- (void)setExtraDimmingVisible:(BOOL)a0;
- (void)disableExtraDimmingForSchedule;
- (void)enforceExtraDimSchedule;
- (void)scheduleNextExtraDimBoundary;
- (void)extraDimBoundaryReached:(id)a0;
- (void)extraDimClockChanged:(id)a0;
- (float)desiredPanelWidthForScreen:(CGRect)a0;
- (float)desiredPanelHeight;
- (float)adaptiveBasePanelHeight;
- (float)settingsExpansionForBaseHeight:(float)a0;
- (void)updateAdaptivePanelHeightAnimated:(BOOL)a0;
- (id)switchButton:(id)a0 title:(id)a1 frame:(CGRect)a2 action:(SEL)a3;
- (id)sliderWithFrame:(CGRect)a0 action:(SEL)a1;
- (id)sliderRowNamed:(id)a0 frame:(CGRect)a1 fallback:(SEL)a2;
- (id)positionRowWithFrame:(CGRect)a0;
- (id)mediaButtonNamed:(id)a0 frame:(CGRect)a1 tag:(int)a2;
- (void)buildContents;
- (void)install;
- (void)attachEdgeRecognizers;
- (void)systemWindowChanged:(id)a0;
- (void)mediaStateChanged:(id)a0;
- (void)volumeStateChanged:(id)a0;
- (void)reapplyExtraDimmingIfNeeded;
- (void)restoreExtraDimmingAfterWake;
- (void)brightnessStateChanged:(id)a0;
- (BOOL)gestureRecognizer:(id)a0 shouldReceiveTouch:(id)a1;
- (BOOL)gestureRecognizerShouldBegin:(id)a0;
- (BOOL)gestureRecognizer:(id)a0 shouldRecognizeSimultaneouslyWithGestureRecognizer:(id)a1;
- (void)keepAwake;
- (void)releaseLockScreenAwake;
- (void)setVisible:(float)a0;
- (float)visible;
- (void)updateSwitchButton:(id)a0 active:(BOOL)a1;
- (void)refreshSwitchButtons;
- (void)refreshCloseAppsButton;
- (void)refreshScreenRecordingButton;
- (void)refreshVoiceRecordingButton;
- (void)refreshState;
- (void)setMediaTitleVisible:(BOOL)a0 animated:(BOOL)a1;
- (void)refreshMedia;
- (void)updatePositionLabelsForValue:(double)a0 duration:(double)a1;
- (CGRect)playerContainerFrameForPositionVisible:(BOOL)a0;
- (void)setPositionControlsVisible:(BOOL)a0 animated:(BOOL)a1;
- (void)updatePositionSliderFromRemoteCache;
- (void)updatePositionSlider;
- (void)positionTick:(id)a0;
- (void)startPositionTimer;
- (void)stopPositionTimer;
- (void)stopRemoteDrag;
- (float)capturePanelMotion;
- (void)keepAwakeDuringDrag;
- (void)openAnimated:(BOOL)a0;
- (void)closeAnimated:(BOOL)a0;
- (void)dismissForSystemUI;
- (void)closeFromTap:(id)a0;
- (void)handlePan:(id)a0;
- (void)remoteWatchdogTick:(id)a0;
- (void)receiveRemoteDrag:(unsigned long long)a0;
- (void)settleFrom:(float)a0 velocity:(float)a1;
- (void)positionTrackingBegan:(id)a0;
- (void)positionChanged:(id)a0;
- (void)positionTrackingCancelled:(id)a0;
- (void)positionTrackingEnded:(id)a0;
- (void)invalidateMusicShuffleCache;
- (void)invalidateMusicShuffleCacheIfNeeded;
- (void)requestMusicShuffleReadForBundle:(id)a0;
- (void)refreshShuffleButton;
- (void)renderShuffleButtonFromCache;
- (BOOL)toggleMusicShuffleIfAvailable;
- (void)refreshBackgroundPlaybackIndicator;
- (void)cancelBackgroundPlayback;
- (BOOL)backgroundPlaybackHasAudio;
- (BOOL)backgroundPlaybackSourceChanged;
- (void)backgroundPlaybackStateChanged;
- (void)backgroundPlaybackDeadline:(id)a0;
- (void)armBackgroundPlaybackForBundle:(id)a0;
- (void)shufflePressed:(id)a0;
- (void)mediaPressed:(id)a0;
- (void)toggleSwitch:(id)a0;
- (void)screenRecordingPressed:(id)a0;
- (void)voiceRecordingPressed:(id)a0;
- (void)utilityPressed:(id)a0;
- (void)alertView:(id)a0 clickedButtonAtIndex:(int)a1;
- (void)openSwitchSettings:(id)a0;
- (void)releaseTorchDevice;
- (BOOL)turnOnFlashlightHardware;
- (void)turnOffFlashlightHardware;
- (void)reassertRequestedFlashlight;
- (void)scheduleFlashlightRecovery;
- (void)scheduleFlashlightKeepAliveForSerial:(unsigned int)a0;
- (void)observeValueForKeyPath:(id)a0 ofObject:(id)a1 change:(id)a2 context:(void *)a3;
- (void)stopRequestedFlashlight;
- (void)flashlightPressed:(id)a0;
- (void)launchShortcutIdentifierWhenUnlocked:(id)a0 remainingChecks:(unsigned int)a1;
- (void)openShortcut:(id)a0;
- (void)openNowPlayingApplication:(id)a0;
- (void)beginBrightnessTransaction;
- (void)endBrightnessTransaction;
- (void)brightnessTrackingBegan:(id)a0;
- (void)brightnessChanged:(id)a0;
- (void)offerExtraDimmingIfNeeded;
- (void)brightnessStep:(id)a0;
- (void)volumeChanged:(id)a0;
- (void)volumeStep:(id)a0;
- (id)settingsLabel:(id)a0 y:(float)a1;
- (BOOL)autoBrightnessEnabled;
- (void)refreshExpandedSettings;
- (void)settingsVolumeChanged:(id)a0;
- (void)settingsAutoBrightnessChanged:(id)a0;
- (void)settingsExtraDimChanged:(id)a0;
- (void)settingsDimStrengthChanged:(id)a0;
- (void)settingsDimStrengthEnded:(id)a0;
- (void)updateDisclosureArrows;
- (void)dismissExpandedSettingsAnimated:(BOOL)a0;
- (void)settingsBackdropPressed:(id)a0;
- (void)expandedSettingsPressed:(id)a0;
- (id)appDrawerIdentifiers;
- (id)appDrawerApplication:(id)a0;
- (BOOL)appDrawerCloseIdentifier:(id)a0 manual:(BOOL)a1;
- (void)layoutAppDrawerButtons;
- (void)setAppDrawerLayoutExpanded:(BOOL)a0;
- (void)updateAppDrawerVisibilityAnimated:(BOOL)a0;
- (void)finishAppDrawerBatch;
- (void)animateAppDrawerRemoval:(id)a0 serial:(unsigned int)a1 direction:(float)a2 completion:(void (^)(void))a3;
- (void)runAppDrawerBatchAtIndex:(unsigned int)a0 serial:(unsigned int)a1;
- (void)appDrawerIconPressed:(id)a0;
- (void)closeAppDrawerButton:(id)a0 direction:(float)a1;
- (void)appDrawerIconHeld:(id)a0;
- (void)appDrawerIconSwiped:(id)a0;
- (void)cancelAppDrawerClosing;
- (void)closeAllFromAppDrawer;
- (void)showAppCloseDrawer;
+ (id)shared;
@end

@interface CSAppSide : NSObject {
@public
	float _offset;
	BOOL _dragActive;
	BOOL _dragDirty;
	BOOL _installed;
	int _token;
	unsigned int _dragSession;
	unsigned short _dragSequence;
	double _lastDragSendAt;
	CADisplayLink * _dragDisplayLink;
	UIPanGestureRecognizer * _activePan;
}
- (void)install;
- (void)attachToApplicationWindows;
- (void)reassert:(id)a0;
- (BOOL)gestureRecognizer:(id)a0 shouldReceiveTouch:(id)a1;
- (BOOL)gestureRecognizerShouldBegin:(id)a0;
- (BOOL)gestureRecognizer:(id)a0 shouldRecognizeSimultaneouslyWithGestureRecognizer:(id)a1;
- (void)stopDragTransport;
- (void)sendDragPhase:(int)a0 velocity:(float)a1;
- (void)cancelDragTransport;
- (void)applicationLeftForeground:(id)a0;
- (void)sourceWindowHidden:(id)a0;
- (void)dragFrame:(id)a0;
- (void)handleDrag:(id)a0;
+ (id)shared;
@end

