#pragma once


/// Includes
#include "resource.h"
#include <windows.h>
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <wchar.h>
#include <math.h>
#include <d2d1.h>
#include <d2d1helper.h>
#include <dwrite.h>
#include <wincodec.h>


/// <summary>
/// 
/// </summary>
/// <typeparam name="Interface"></typeparam>
/// <param name="ppInterfaceToRelease"></param>
template<typename Interface>
inline void SafeRelease(Interface** ppInterfaceToRelease)
{
    if (*ppInterfaceToRelease != NULL)
    {
        (*ppInterfaceToRelease)->Release();
        (*ppInterfaceToRelease) = NULL;
    }
}


/// Macros
#ifndef Assert
#if defined( DEBUG ) || defined( _DEBUG )
#define Assert(b) do {if (!(b)) {OutputDebugStringA("Assert: " #b "\n");}} while(0)
#else
#define Assert(b)
#endif //DEBUG || _DEBUG
#endif

#ifndef HINST_THISCOMPONENT
EXTERN_C IMAGE_DOS_HEADER __ImageBase;
#define HINST_THISCOMPONENT ((HINSTANCE)&__ImageBase)
#endif

/// <summary>
/// Direct2D Window class
/// </summary>
class D2DWnd
{
public:
    
    /// <summary>
    /// Constructor
    /// </summary>
    D2DWnd();

    /// <summary>
    /// Destructor
    /// </summary>
    ~D2DWnd();

    
    /// <summary>
    /// Register the window class and call methods for instantiating drawing resources 
    /// </summary>
    /// <returns>Indicates the success or failure of the function</returns>
    HRESULT Initialize();
    
    /// <summary>
    /// Process and dispatch messages
    /// </summary>
    void RunMessageLoop();

private:

    /// <summary>
    /// Initialize device-independent resources
    /// </summary>
    /// <returns>Indicates the success or failure of the function</returns>
    HRESULT CreateDeviceIndependentResources();

    // Initialize device-dependent resources
    HRESULT CreateDeviceResources();

    // Release device-dependent resource
    void DiscardDeviceResources();

    // Draw content
    HRESULT OnRender();

    // Resize the render target
    void OnResize(UINT width, UINT height);

    // The windows procedure
    static LRESULT CALLBACK WndProc(
        HWND hWnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam
    );

    HWND m_hwnd;
    ID2D1Factory* m_pDirect2dFactory;
    ID2D1HwndRenderTarget* m_pRenderTarget;
    ID2D1SolidColorBrush* m_pLightSlateGrayBrush;
    ID2D1SolidColorBrush* m_pCornflowerBlueBrush;
};