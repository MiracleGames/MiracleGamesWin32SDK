// CppApp.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "CppApp.h"
#include <nlohmann/json.hpp>
#include <objbase.h>

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

//MG SDK相关的全局变量
HINSTANCE g_hDLL = NULL; 
HWND g_hwndLog = NULL;
HWND g_hwndMain = NULL;
bool g_comInitialized = false;
 
// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.
    // 初始化 COM 为 STA
    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (SUCCEEDED(hr)) {
        g_comInitialized = true;
    }
    else {
        MessageBox(nullptr, L"COM初始化失败", L"错误", MB_ICONERROR);
        return FALSE;
    }

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_CPPAPP, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CPPAPP));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    // 清理 COM
    if (g_comInitialized) {
        CoUninitialize();
    }

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CPPAPP));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_CPPAPP);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, 1260, 800, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   g_hwndMain = hWnd;
   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

#pragma region //参数定义
// App Log
void AppendLog(const wchar_t* format, ...) {
    if (!g_hwndLog) return;

    wchar_t buffer[1024];
    va_list args;
    va_start(args, format);
    vswprintf_s(buffer, format, args);
    va_end(args);

    int len = GetWindowTextLength(g_hwndLog);
    SendMessage(g_hwndLog, EM_SETSEL, len, len);
    SendMessage(g_hwndLog, EM_REPLACESEL, FALSE, (LPARAM)buffer);
    SendMessage(g_hwndLog, EM_REPLACESEL, FALSE, (LPARAM)L"\r\n");
}

void AppendLogUtf8(const char* utf8) {
    if (!g_hwndLog || !utf8) return;

    int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, nullptr, 0);
    if (wlen <= 0) return;

    std::wstring wstr(wlen - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8, -1, &wstr[0], wlen);

    int len = GetWindowTextLength(g_hwndLog);
    SendMessage(g_hwndLog, EM_SETSEL, len, len);
    SendMessage(g_hwndLog, EM_REPLACESEL, FALSE, (LPARAM)wstr.c_str());
    SendMessage(g_hwndLog, EM_REPLACESEL, FALSE, (LPARAM)L"\r\n");
}
// 定义自定义消息
#define WM_SHOW_ADVERT (WM_USER + 300)
#define WM_SHOW_OPENSCREEN_ADVERT (WM_USER + 301)
#define WM_DESTROY_CMP (WM_USER + 310)
#define WM_DESTROY_ADVERT (WM_USER + 311) 
 
const char* YourAppKey = "8647026706";
const char* MgGoodsKey = "952D6F5C23C9065";                        //MG商品标识
const char* MgCallbackId = "14df40e9-f566-11ed-8b41-263ab2cdee42"; //支付回调Id
const char* XboxStoreId = "9N2TK2DRMNQ0";
const char* XboxProductScid = "00000000-0000-0000-0000-0000771f4052";
#pragma endregion


void CreateControls(HWND hWnd) {
    int y = 10; 
    int width = 150;
    int x2 = 20 + width;
    int width2 = 150;
    CreateWindowW(L"BUTTON", L"1.Login", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y, width, 30, hWnd, (HMENU)ID_BTN_LOGIN, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Open MG Community", WS_CHILD | BS_DEFPUSHBUTTON,
        x2, y, width2, 30, hWnd, (HMENU)ID_BTN_MGBUBBLE, hInst, NULL);
    CreateWindowW(L"BUTTON", L"2.Xbox Pay", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_MSPAY, hInst, NULL);
    CreateWindowW(L"BUTTON", L"3.Get Achievement", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_GETACHIEVEMENTS, hInst, NULL);
    CreateWindowW(L"STATIC", L"3.1.Achievement Id", WS_VISIBLE | WS_CHILD | SS_LEFT,
        10, y += 35, width, 20, hWnd, NULL, hInst, NULL);
    CreateWindowW(L"EDIT", L"",WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        x2, y, width2, 30, hWnd,(HMENU)ID_EDIT_ACHIEVEMENTID, hInst, NULL);
    CreateWindowW(L"STATIC", L"3.1.Achievement", WS_VISIBLE | WS_CHILD | SS_LEFT,
        10, y += 35, width, 20, hWnd, NULL, hInst, NULL);
    CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        x2, y, width2, 30, hWnd, (HMENU)ID_EDIT_ACHIEVEMENT, hInst, NULL);
    CreateWindowW(L"BUTTON", L"3.2.Set Achievement", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_SETACHIEVEMENT, hInst, NULL);

    CreateWindowW(L"STATIC", L"4.Check Privilege", WS_VISIBLE | WS_CHILD | SS_LEFT,
        10, y += 40, width, 20, hWnd, NULL, hInst, NULL);
    CreateWindowW(L"BUTTON", L"4.1.User AgeGroup", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        x2, y, width, 30, hWnd, (HMENU)ID_BTN_USERAGEGROUP, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Multiplayer", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_MULTIPLAYER, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Resolve Privilege", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        x2, y, width2, 30, hWnd, (HMENU)ID_BTN_RESOLVEMULTIPLAYER, hInst, NULL);
    CreateWindowW(L"BUTTON", L"CrossPlay", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_CROSSPLAY, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Resolve CrossPlay", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        x2, y, width2, 30, hWnd, (HMENU)ID_BTN_RESOLVECROSSPLAY, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Communications", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_COMMUNICATIONS, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Resolve Communications", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        x2, y, width2, 30, hWnd, (HMENU)ID_BTN_RESOLVECOMMUNICATIONS, hInst, NULL);
    CreateWindowW(L"BUTTON", L"UserGeneratedContent", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_USERGENERATEDCONTENT, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Resolve UserGeneratedContent", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        x2, y, width2, 30, hWnd, (HMENU)ID_BTN_RESOLVEUSERGENERATEDCONTENT, hInst, NULL);
    CreateWindowW(L"BUTTON", L"SocialNetworkSharing", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_SOCIALNETWORKSHARING, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Resolve SocialNetworkSharing", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        x2, y, width2, 30, hWnd, (HMENU)ID_BTN_RESOLVESOCIALNETWORKSHARING, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Sessions", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_SESSIONS, hInst, NULL);
    CreateWindowW(L"BUTTON", L"Resolve Sessions", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        x2, y, width2, 30, hWnd, (HMENU)ID_BTN_RESOLVESESSIONS, hInst, NULL);

    CreateWindowW(L"BUTTON", L"5.Get Cloud Data", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 40, width, 30, hWnd, (HMENU)ID_BTN_GETCLOUDDATA, hInst, NULL);
    CreateWindowW(L"STATIC", L"5.1.Cloud Data", WS_VISIBLE | WS_CHILD | SS_LEFT,
        10, y += 35, width, 20, hWnd, NULL, hInst, NULL);
    CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        10, y += 25, 310, 90, hWnd, (HMENU)ID_EDIT_CLOUDDATA, hInst, NULL);
    CreateWindowW(L"BUTTON", L"5.2.Save Cloud Data", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 95, width, 30, hWnd, (HMENU)ID_BTN_SAVECLOUDDATA, hInst, NULL);

    CreateWindowW(L"BUTTON", L"6.1.Check Rate", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_CHECKRATE, hInst, NULL);
    HWND hBtnShowRate = CreateWindowW(L"BUTTON", L"6.2.Show Rate", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        10, y += 35, width, 30, hWnd, (HMENU)ID_BTN_SHOWRATE, hInst, NULL);
    //EnableWindow(hBtnShowRate, FALSE);

    // Log
    int logx = x2 + width2 + 10;
    g_hwndLog = CreateWindow(L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL,
        logx, 10, 900, 700, hWnd, (HMENU)ID_TXT_LOG, hInst, NULL);
}

// 注册回调函数
void RegisterCallbackEvent(HINSTANCE hdll) {
    // Register the initialisation completion callback event
    if (auto func = (InitCompleteEvent)GetProcAddress(hdll, "InitCompleteEvents")) // 初始化完成后的回调函数
        func(onInitCompleteEvent);
    if (auto func = (LoginCompleteEvent)GetProcAddress(hdll, "LoginCompleteEvents")) // 登录成功后的回调函数
        func(onLoginCompleteEvent);
    if (auto func = (AssetChangedJsonEvent)GetProcAddress(hdll, "AssetChangedJsonEvent")) // 客户端资产变更事件回调函数
        func(onAssetsChangedEvent);
    if (auto func = (PaymentCompleteEvent)GetProcAddress(hdll, "PaymentCompleteEvent")) // 支付完成事件的回调函数
        func(onPaymentCompleteEvent);  
    if (auto func = (IsRatingReviewEvents)GetProcAddress(hdll, "IsRatingReviewEvents")) // 判断用户是否进行过评论的回调函数
        func(onIsRatingReviewEvent);
    if (auto func = (ShowRatingReviewEvents)GetProcAddress(hdll, "ShowRatingReviewEvents")) // 接收评论结果的回调函数
        func(onShowRatingReviewEvent); 

    if (auto func = (PushUriEvent)GetProcAddress(hdll, "PushUriEvent")) // 获取推送Uri的回调函数
        func(onPushUriEvent); 
    if (auto func = (AntiAddictionCloseGameEvent)GetProcAddress(hdll, "AntiAddictionCloseGameEvent")) // 防沉迷认证失败，需要由客户端负责关闭程序
        func(onAntiAddictionCloseGameEvent);

    if (auto func = (ResolvePrivilegeEvent)GetProcAddress(hdll, "ResolvePrivilegeEvent"))
        func(onResolvePrivilegeEvent); 
    if (auto func = (GetCloudDataEvent)GetProcAddress(hdll, "GetCloudDataEvent"))
        func(onGetCloudDataEvent);
    if (auto func = (SaveCloudDataEvent)GetProcAddress(hdll, "SaveCloudDataEvent"))
        func(onSaveCloudDataEvent);
}

void InitMgSdk(HWND hWnd) {
    if (g_hDLL) return;

    g_hDLL = LoadLibrary(L"MgSDKCSharpDLL.dll");
    if (g_hDLL) { 
        RegisterCallbackEvent(g_hDLL);

        //SDK 初始化
        setupAsync(g_hDLL);
    }
}
//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        CreateControls(hWnd);
        InitMgSdk(hWnd);//初始化SDK
        break;
    }
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case ID_BTN_LOGIN:
                openMgLogin();
                break;
            case ID_BTN_MSPAY:
                openMgStore(1);
                break;
            case ID_BTN_MGBUBBLE:
                openMgBubble(g_hDLL);
                break;
            case ID_BTN_GETACHIEVEMENTS:
                getAchievements();
                break;
            case ID_BTN_SETACHIEVEMENT:
                updateAchievement();
                break;
            case ID_BTN_USERAGEGROUP:
                getUserAgeGroup();
                break;
            // Multiplayer=254，CrossPlay=185，Communications=252，UserGeneratedContent=247，SocialNetworkSharing=220，Sessions=189
            case ID_BTN_MULTIPLAYER:
                checkUserPrivilege(254);
                break;
            case ID_BTN_RESOLVEMULTIPLAYER:
                resolvePrivilege(254);
                break;
            case ID_BTN_CROSSPLAY:
                checkUserPrivilege(185);
                break;
            case ID_BTN_RESOLVECROSSPLAY:
                resolvePrivilege(185);
                break;
            case ID_BTN_COMMUNICATIONS:
                checkUserPrivilege(252);
                break;
            case ID_BTN_RESOLVECOMMUNICATIONS:
                resolvePrivilege(252);
                break;
            case ID_BTN_USERGENERATEDCONTENT:
                checkUserPrivilege(247);
                break;
            case ID_BTN_RESOLVEUSERGENERATEDCONTENT:
                resolvePrivilege(247);
                break;
            case ID_BTN_SOCIALNETWORKSHARING:
                checkUserPrivilege(220);
                break;
            case ID_BTN_RESOLVESOCIALNETWORKSHARING:
                resolvePrivilege(220);
                break;
            case ID_BTN_SESSIONS:
                checkUserPrivilege(189);
                break;
            case ID_BTN_RESOLVESESSIONS:
                resolvePrivilege(189);
                break;
                
            case ID_BTN_GETCLOUDDATA:
                getCloudData();
                break;
            case ID_BTN_SAVECLOUDDATA:
                saveCloudData();
                break;

            case ID_BTN_CHECKRATE:
                isRatingReview();
                break;
            case ID_BTN_SHOWRATE:
                showRatingReview();
                break;
            //case ID_BTN_AD1:
            //{//插屏
            ////    CreateInterstitialAdPannel(hWnd);
            ////    nlohmann::json json_obj = {
            ////      {"advertplaceKey", InterstitialAdKey},
            ////      {"appType", 1},
            ////      {"adType", 1},//1.插屏 2.横幅 3.对联 4.全屏插播 5.开屏 6.退屏 7.激励视频 
            ////      {"handle",reinterpret_cast<int>(g_hPnlInterstitial)}
            ////    };
            ////    std::string jsonStr = json_obj.dump();
            ////    openMGAdvert(jsonStr.c_str()); 
            //    break;
            //}
             
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break; 
    case WM_SHOW_OPENSCREEN_ADVERT:
    { 
        return 0;
    }
     
    case WM_DESTROY_ADVERT: {
        const char* json = reinterpret_cast<const char*>(lParam);
        if (json) {
            try
            {
                nlohmann::json json_obj = nlohmann::json::parse(json);
                std::string unitId = json_obj["advertplaceKey"];
            }
            catch (const std::exception& ex)
            {
            }
            free((void*)json);
        }
        return 0;
    }
    case WM_SIZE:
    { 
        if (wParam == SIZE_RESTORED || wParam == SIZE_MAXIMIZED)
        {
            int parentWidth = LOWORD(lParam);
            int parentHeight = HIWORD(lParam);
        }
    }    
    break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: Add any drawing code that uses hdc here...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }  
    return (INT_PTR)FALSE;
}

#pragma region //1.SDK Initialisation
void setupAsync(HINSTANCE hdll) {
    try
    {
        SetupAsync func = (SetupAsync)GetProcAddress(hdll, "SetupAsync");
        func(YourAppKey, XboxStoreId, XboxProductScid);
    }
    catch (...)
    {
    }
}
// Initialise callback functions
void onInitCompleteEvent(char* s) {
    try
    {
        AppendLog(L"SDK Initialization: %hs", s); 
        if (s[0] == '1') { 
            //success
        } 
    }
    catch (...)
    {
    }
}
#pragma endregion

#pragma region  //2.Login / MG Community
// Open Login
void openMgLogin() {
    OpenMgLogin func = (OpenMgLogin)GetProcAddress(g_hDLL, "OpenMgLogin");
    func();
}
// Login completion callback function
void onLoginCompleteEvent(char* s) {
    if (s[0] == '1') {
        AppendLog(L"onLoginComplete: %hs", s);

        //1,Login Successful
        //... 
        isOpenMgBubble(g_hDLL);

        char* userId = strstr(s, "userId=");
        char* userName = strstr(s, "userName=");
        char* userToken = strstr(s, "userToken=");
    }
}
bool isOpenMgBubble(HINSTANCE hdll) {
    IsOpenMgBubble func = (IsOpenMgBubble)GetProcAddress(hdll, "IsOpenMgBubble");
    bool res = func();
    if (res)
    {
        AppendLog(L"MG bubble permission has been opened in the background");

        //Show MG Bubble button

        HWND hBtn = GetDlgItem(g_hwndMain, ID_BTN_MGBUBBLE);
        ShowWindow(hBtn, SW_SHOW);
    }
    return res;
}
//Open MG Community
void openMgBubble(HINSTANCE hdll) {
    OpenMgBubble func = (OpenMgBubble)GetProcAddress(hdll, "OpenMgBubble");
    func();
}
#pragma endregion

#pragma region //3.Achievement
void getAchievements() {
    try
    {
        auto func = (GetAchievements)GetProcAddress(g_hDLL, "GetAchievements");
        char* result = func();
        AppendLog(L"GetAchievements: %hs", result);
    }
    catch (...)
    {
    }
}

void updateAchievement() {
    wchar_t idBuf[256] = { 0 };
    GetWindowTextW(GetDlgItem(g_hwndMain, ID_EDIT_ACHIEVEMENTID), idBuf, 256);

    wchar_t achBuf[64] = { 0 };
    GetWindowTextW(GetDlgItem(g_hwndMain, ID_EDIT_ACHIEVEMENT), achBuf, 64);
    UINT32 achievement = (UINT32)wcstoul(achBuf, nullptr, 10);
    int len = WideCharToMultiByte(CP_UTF8, 0, idBuf, -1, nullptr, 0, nullptr, nullptr);
    std::string achievementId(len > 0 ? len - 1 : 0, '\0');
    if (len > 1)
        WideCharToMultiByte(CP_UTF8, 0, idBuf, -1, &achievementId[0], len, nullptr, nullptr);

    UpdateAchievement func = (UpdateAchievement)GetProcAddress(g_hDLL, "UpdateAchievement");
    bool ok = func(achievementId.c_str(), achievement);

    AppendLog(L"UpdateAchievement: id=%hs, achievement=%u, result=%hs", achievementId.c_str(), (unsigned)achievement, ok ? "true" : "false");
}
#pragma endregion

#pragma region  //4.Payment
// Open Mg Store 
void openMgStore(int isOnlyMsPay) {
    if (auto func = (OpenMgStore)GetProcAddress(g_hDLL, "OpenMgStore")) {
        nlohmann::json json_obj = {
                 {"goodsKey",MgGoodsKey},
                 { "callback", MgCallbackId },
                 {"comment", "abc132"}
        };
        std::string jsonStr = json_obj.dump();
        func(jsonStr.c_str());
    }
}

// After successful payment, the client receives the asset change callback function
void onAssetsChangedEvent(char* s) {
    //onAssetsChange: {"Assets":[{"Id":"7B3E88A55A20241223180728","Comment":"ProductId123-OrderKey123","DigitalGoods":{"Name":"%E5%95%86%E5%93%811","Tag":"product_1Yuan_tag%E5%8F%82%E6%95%B0%3Aa%3D1%7Cb%3D2%24c%3D3","Price":"0.01","Count":1}}],"EventType":1}
    AppendLog(L"onAssetsChangedEvent: %hs", s);
    nlohmann::json json_obj = nlohmann::json::parse(s);
    nlohmann::json assets = json_obj["Assets"];
    for (size_t i = 0; i < assets.size(); ++i) {// JSON parsing here should loop through values
        //game props

        std::string orderId = assets[i]["Id"];
        reportFulfillment(orderId.c_str()); // Write-off of assets
    }
}
// Write-off of assets
void reportFulfillment(const char* orderId) {
    ReportFulfillment func = (ReportFulfillment)GetProcAddress(g_hDLL, "ReportFulfillment");
    bool res = func(orderId);
    if (res)
    {
        //success
        AppendLog(L"orderId %hs ,assets have been written off", orderId);
    }
}

// Payment Complete Callback Function
void onPaymentCompleteEvent(char* s) {
    //example：{"Comment":"adcd-efg123","OrderKey":"7B3E88A55A20241127173952","GoodsKey":"","Amount":"0.01","Result":"success","TransactionId":""}
    nlohmann::json json_obj = nlohmann::json::parse(s);
    std::string strResult = json_obj["Result"];
    if (strResult == "success")
    {
        std::string strPrice = json_obj["Amount"];
        double price = std::stod(strPrice);
       
        std::string orderId = json_obj["OrderKey"];
        AppendLog(L"onPaymentCompleteEvent,orderKey is %hs", orderId.c_str());
    }
}
#pragma endregion

#pragma region  //5.Privilege
void getUserAgeGroup() {
    try
    {
        auto func = (GetUserAgeGroup)GetProcAddress(g_hDLL, "GetUserAgeGroup");
        int result = func();
        AppendLog(L"GetUserAgeGroup: %d", result);
    }
    catch (...)
    {
    }
}

void checkUserPrivilege(int privilege) {
    try
    {
        if (auto func = (CheckUserPrivilege)GetProcAddress(g_hDLL, "CheckUserPrivilege")) {
            bool result = func(privilege);
            AppendLog(L"CheckUserPrivilege: privilegeid=%d, result=%hs", privilege, result ? "true" : "false");
        }
    }
    catch (...)
    {      
    } 
}

void resolvePrivilege(int privilege) {
    try
    {
        if (auto func = (ResolvePrivilege)GetProcAddress(g_hDLL, "ResolvePrivilege")) {
            func(privilege);
            AppendLog(L"ResolvePrivilege: privilegeid=%d", privilege);
        }
    }
    catch (...)
    {
    }
} 

void onResolvePrivilegeEvent(char* s) {
    AppendLog(L"onResolvePrivilegeEvent Callback: %hs", s);
}
#pragma endregion

#pragma region //6.Cloud data
void getCloudData() {
    try
    {
        const char* containerName = "slot0";
        const char* blobName = "player.dat";
        if (auto func = (GetCloudData)GetProcAddress(g_hDLL, "GetCloudData")) {
            func(containerName, blobName);
            AppendLog(L"Get cloud data");
        }
    }
    catch (...)
    {
    }
}
void saveCloudData(){
    try
    {
        wchar_t contentBuf[256] = { 0 };
        GetWindowTextW(GetDlgItem(g_hwndMain, ID_EDIT_CLOUDDATA), contentBuf, 256);
        int len = WideCharToMultiByte(CP_UTF8, 0, contentBuf, -1, nullptr, 0, nullptr, nullptr);
        std::string contentStr(len > 0 ? len - 1 : 0, '\0');
        if (len > 1)
            WideCharToMultiByte(CP_UTF8, 0, contentBuf, -1, &contentStr[0], len, nullptr, nullptr);

        const char* containerName = "slot0";
        const char* blobName = "player.dat";
        if (auto func = (SaveCloudData)GetProcAddress(g_hDLL, "SaveCloudData")) {
            func(containerName, blobName, contentStr.c_str());
            AppendLog(L"Save cloud data");
        } 
    }
    catch (...)
    {
    }
}
void onGetCloudDataEvent(char* s) {
    AppendLog(L"onGetCloudDataEvent Callback:");
    AppendLogUtf8(s); 
}
void onSaveCloudDataEvent(char* s) {
    AppendLog(L"onSaveCloudDataEvent Callback:");
    AppendLogUtf8(s);
}
#pragma endregion

#pragma region //7.Rating Review
//Whether the user has commented on the application interface
void isRatingReview() {
    IsRatingReview func = (IsRatingReview)GetProcAddress(g_hDLL, "IsRatingReview");
    func();
} 
void onIsRatingReviewEvent(char* s) {
    AppendLog(L"onIsRatingReviewEvent: %hs", s);
    if (s[0] == '1') {
        // s:
        // 1,User has commented
        // 0,The user hasn't commented yet
    }
    else if (s[0] == '0') {
        //..
        
        //EnableWindow(GetDlgItem(g_hwndMain, ID_BTN_SHOWRATE), TRUE);
    }
}

//Callback event to determine if the user has commented on the app
void showRatingReview() {
    ShowRatingReview func = (ShowRatingReview)GetProcAddress(g_hDLL, "ShowRatingReview");
    func();
}
void onShowRatingReviewEvent(char* s) {
    AppendLog(L"onShowRatingReviewEvent: %hs", s);
    // s:
    // 1,User comments succeeded
    // 0,User comment failed, close the ratingReview window directly and so on  
}
#pragma endregion

#pragma region  //7.Push
void onPushUriEvent(char* s) {
    AppendLog(L"Push URI is: %hs", s);

    //将推动uri传给游戏服务器
}
#pragma endregion

#pragma region //8.Anti-Addiction
//Close the game event after failing the anti-addiction authentication, the callback returns the string "1".
void onAntiAddictionCloseGameEvent(char* s) {
    AppendLog(L"onAntiAddictionCloseGame:%s\n", s);
    //Close game logic implemented by the game client
    //...
}
#pragma endregion