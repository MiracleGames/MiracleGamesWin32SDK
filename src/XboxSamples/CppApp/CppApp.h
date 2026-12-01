#pragma once

#include "resource.h"

// 全局 DLL 句柄
//extern HINSTANCE hDLL;

// 回调函数类型定义
typedef void(*CallbackDelegate)(char* s);
typedef void(*PayWindowCloseDelegate)();

// DLL 函数类型定义
typedef char* (WINAPI* GetStr)(const char* parama, const char* paramb);
typedef void(WINAPI* OpenMgLog)(bool isError);//dll Output Log,Pass in isError,True is on
  
typedef void(WINAPI* SetupAsync)(const char* appkey, const char* xboxStoreId, const char* xboxProductScid);// dll Initialize the function, passing in the AppKey
typedef void(WINAPI* InitCompleteEvent)(CallbackDelegate onInitComplete);
typedef void(WINAPI* PushUriEvent)(CallbackDelegate onPushUri); // Uri required by Microsoft push
typedef void(WINAPI* AntiAddictionCloseGameEvent)(CallbackDelegate onAntiAddictionCloseGame); 

typedef void(WINAPI* OpenMgLogin)();// dll Login function
typedef int(WINAPI* GetUserAgeGroup)(); 
typedef void(WINAPI* LoginCompleteEvent)(CallbackDelegate onLoginCompleted); // Login complete callback, returns "0,userId=xxx,userName=xxx,userToken=xxx"
typedef bool(WINAPI* IsOpenMgBubble)();
typedef void(WINAPI* OpenMgBubble)();

typedef void(WINAPI* OpenMgStore)(const char* data);
typedef void(WINAPI* PayWindowCloseEvent)(PayWindowCloseDelegate onPayWindowClosed); // Callback when the payment list interface and code scanning payment interface are closed
typedef void(WINAPI* AssetChangedJsonEvent)(CallbackDelegate onAssetsChanged); // Client: Asset change callback
typedef void(WINAPI* PaymentCompleteEvent)(CallbackDelegate onPaymentCompleted); // Client: Payment complete callback
typedef bool(WINAPI* ReportFulfillment)(const char* orderId);

typedef char* (WINAPI* GetAchievements)();
typedef bool (WINAPI* UpdateAchievement)(const char* achievementId, UINT32 achievement);
typedef bool (WINAPI* CheckUserPrivilege)(int privilege);
typedef void (WINAPI* ResolvePrivilege)(int privilege);
typedef void (WINAPI* ResolvePrivilegeEvent)(CallbackDelegate callback);

typedef void (WINAPI* GetCloudData)(const char* containerName, const char* blobName);
typedef void (WINAPI* SaveCloudData)(const char* containerName, const char* blobName, const char* content);
typedef void (WINAPI* GetCloudDataEvent)(CallbackDelegate callback);
typedef void (WINAPI* SaveCloudDataEvent)(CallbackDelegate callback);

typedef void(WINAPI* IsRatingReview)(); // Judge whether the user has commented on the application (if the number of comments is greater than 1, it is already commented)
typedef void(WINAPI* IsRatingReviewEvents)(CallbackDelegate onIsRatingReview); // Event callback judge whether the user has commented on the application
typedef void(WINAPI* ShowRatingReview)(); // Call up Microsoft comment function
typedef void(WINAPI* ShowRatingReviewEvents)(CallbackDelegate onShowRatingReview); // Event callback after Microsoft comment


// SDK 操作函数声明  
void setupAsync(HINSTANCE hdll);
void openMgLogin();
void getUserAgeGroup();
bool isOpenMgBubble(HINSTANCE hdll);
void openMgBubble(HINSTANCE hdll);
void openMgStore(int isOnlyMsPay);
void reportFulfillment(const char* s);
void getAchievements();
void updateAchievement();
void checkUserPrivilege(int privilege);
void resolvePrivilege(int privilege);
void getCloudData();
void saveCloudData(); 
void isRatingReview();
void showRatingReview();
 
// 回调函数声明 
void onInitCompleteEvent(char* s);
void onLoginCompleteEvent(char* s);
void onAssetsChangedEvent(char* s);
void onPaymentCompleteEvent(char* s); 
void onIsRatingReviewEvent(char* s);
void onShowRatingReviewEvent(char* s);
void onPushUriEvent(char* s);
void onAntiAddictionCloseGameEvent(char* s);
void onResolvePrivilegeEvent(char* s);
void onGetCloudDataEvent(char* s);
void onSaveCloudDataEvent(char* s);

// 定义所使用控件 ID 
#define ID_TXT_LOG               101
#define ID_BTN_LOGIN             201
#define ID_BTN_MGBUBBLE          202
#define ID_BTN_MSPAY             203
#define ID_BTN_GETACHIEVEMENTS   204
#define ID_EDIT_ACHIEVEMENTID    205
#define ID_EDIT_ACHIEVEMENT      206
#define ID_BTN_SETACHIEVEMENT    207
#define ID_BTN_MULTIPLAYER         208
#define ID_BTN_RESOLVEMULTIPLAYER  209
#define ID_BTN_CROSSPLAY           210
#define ID_BTN_RESOLVECROSSPLAY    211
#define ID_BTN_COMMUNICATIONS                 212
#define ID_BTN_RESOLVECOMMUNICATIONS          213
#define ID_BTN_USERGENERATEDCONTENT           214
#define ID_BTN_RESOLVEUSERGENERATEDCONTENT    215
#define ID_BTN_SOCIALNETWORKSHARING           216
#define ID_BTN_RESOLVESOCIALNETWORKSHARING    217
#define ID_BTN_SESSIONS           218
#define ID_BTN_RESOLVESESSIONS    219
#define ID_BTN_GETCLOUDDATA       220
#define ID_EDIT_CLOUDDATA         221
#define ID_BTN_SAVECLOUDDATA      222
#define ID_BTN_CHECKRATE          223
#define ID_BTN_SHOWRATE           224
#define ID_BTN_USERAGEGROUP       225