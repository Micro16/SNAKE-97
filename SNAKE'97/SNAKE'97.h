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
#include <memory>
#include "KeyboardCodes.h"


/// <summary>
/// Allows Direct2D interfaces to be safely released
/// </summary>
/// <typeparam name="Interface">Generalization of Direct2D interfaces</typeparam>
/// <param name="ppInterfaceToRelease">The interface to be released</param>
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

    /// <summary>
    /// Closes and destroys the window
    /// </summary>
    void Destroy();

private:

    /// <summary>
    /// Initialize device-independent resources
    /// </summary>
    /// <returns>Indicates the success or failure of the function</returns>
    HRESULT CreateDeviceIndependentResources();

    /// <summary>
    /// Initialize device-dependent resources 
    /// </summary>
    /// <returns>Indicates the success or failure of the function</returns>
    HRESULT CreateDeviceResources();

    /// <summary>
    /// Release device-dependent resource
    /// </summary>
    void DiscardDeviceResources();

    /// <summary>
    /// Draw content 
    /// </summary>
    /// <returns>Indicates the success or failure of the function</returns>
    HRESULT OnRender();

    /// <summary>
    /// Resize the render target 
    /// </summary>
    /// <param name="width">The new width</param>
    /// <param name="height">The new height</param>
    void OnResize(UINT width, UINT height);

    /// <summary>
    /// The windows procedure
    /// </summary>
    /// <param name="hWnd">A handle to the window</param>
    /// <param name="message">The message</param>
    /// <param name="wParam">Additional message information</param>
    /// <param name="lParam">Additional message information</param>
    /// <returns>The result of the message processing, and depends on the message sent.</returns>
    static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);


    //std::unique_ptr<HWND> m_upWindowHandler;
    
    
    HWND m_hwnd;
    ID2D1Factory* m_pDirect2dFactory;
    ID2D1HwndRenderTarget* m_pRenderTarget;
    ID2D1SolidColorBrush* m_pLightSlateGrayBrush;
    ID2D1SolidColorBrush* m_pCornflowerBlueBrush;

};