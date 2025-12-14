/**
 * @file definitions.h
 * @brief Engine API key and mouse button definitions.
 * 
 * This file contains macro definitions for special keyboard keys and mouse button states
 * used in the engine's callback system.
 */

/**
 * @defgroup KeyboardKeys Keyboard Key Definitions
 * @brief Key codes for special keyboard keys used in engine callbacks.
 * @{
 */
#define  ENG_KEY_F1                        0x0001  ///< Function key F1
#define  ENG_KEY_F2                        0x0002  ///< Function key F2
#define  ENG_KEY_F3                        0x0003  ///< Function key F3
#define  ENG_KEY_F4                        0x0004  ///< Function key F4
#define  ENG_KEY_F5                        0x0005  ///< Function key F5
#define  ENG_KEY_F6                        0x0006  ///< Function key F6
#define  ENG_KEY_F7                        0x0007  ///< Function key F7
#define  ENG_KEY_F8                        0x0008  ///< Function key F8
#define  ENG_KEY_F9                        0x0009  ///< Function key F9
#define  ENG_KEY_F10                       0x000A  ///< Function key F10
#define  ENG_KEY_F11                       0x000B  ///< Function key F11
#define  ENG_KEY_F12                       0x000C  ///< Function key F12
#define  ENG_KEY_LEFT                      0x0064  ///< Left arrow key
#define  ENG_KEY_UP                        0x0065  ///< Up arrow key
#define  ENG_KEY_RIGHT                     0x0066  ///< Right arrow key
#define  ENG_KEY_DOWN                      0x0067  ///< Down arrow key
#define  ENG_KEY_PAGE_UP                   0x0068  ///< Page Up key
#define  ENG_KEY_PAGE_DOWN                 0x0069  ///< Page Down key
#define  ENG_KEY_HOME                      0x006A  ///< Home key
#define  ENG_KEY_END                       0x006B  ///< End key
#define  ENG_KEY_INSERT                    0x006C  ///< Insert key
/** @} */

/**
 * @defgroup MouseButtons Mouse Button Definitions
 * @brief Mouse button and state definitions for engine callbacks.
 * @{
 */
#define  ENG_LEFT_BUTTON                   0x0000  ///< Left mouse button
#define  ENG_MIDDLE_BUTTON                 0x0001  ///< Middle mouse button
#define  ENG_RIGHT_BUTTON                  0x0002  ///< Right mouse button
#define  ENG_DOWN                          0x0000  ///< Mouse button down state
#define  ENG_UP                            0x0001  ///< Mouse button up state
#define  ENG_LEFT                          0x0000  ///< Mouse left state (for window entry/exit)
#define  ENG_ENTERED                       0x0001  ///< Mouse entered window state
/** @} */
