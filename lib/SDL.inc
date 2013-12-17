;SDL headers file

;general library
%include 'lib/general.inc'

%include 'lib/SDL_event.inc'
%include 'lib/SDL_video.inc'
%include 'lib/SDL_error.inc'
%include 'lib/SDL_event.inc'
%include 'lib/SDL_timer.inc'
%include 'lib/SDL_endian.inc'

;SDL Init  -----------------------------------------------------
  SDL_INIT_TIMER equ 0x00000001 ; timer subsystem
  SDL_INIT_AUDIO equ 0x00000010 ; audio subsystem
  SDL_INIT_VIDEO equ 0x00000020 ; video subsystem
  SDL_INIT_JOYSTICK equ 0x00000200 ; joystick subsystem
  SDL_INIT_HAPTIC equ 0x00001000 ; haptic (force feedback) subsystem
  SDL_INIT_GAMECONTROLLER equ 0x00002000 ; controller subsystem
  SDL_INIT_EVENTS  equ 0x00004000 ; events subsystem
  
; SDL Window  ------------------------------------------------
;  SDL_WINDOW_SHOWN equ 0x00000004
;  SDL_WINDOWPOS_CENTERED_MASK equ 0x2FFF0000

; SDL Renderer ------------------------------------------------
;  SDL_RENDERER_SOFTWARE equ 0x00000001
;  SDL_RENDERER_ACCELERATED equ 0x00000002
;  SDL_RENDERER_PRESENTVSYNC equ 0x00000004

; SDL Video
  SDL_SWSURFACE equ 0x00000000
  SDL_HWSURFACE equ 0x00000001
  SDL_ASYNCBLIT equ 0x00000004
  ;--------------------------FUNCTIONS EXTERNS-------------------------
  
  ;SDL2 functions are not used here!
  ;extern SDL_CreateWindow
  ;extern SDL_DestroyWindow
  ;extern SDL_CreateRenderer
  ;extern SDL_DestroyRenderer
  ;extern SDL_SetHintWithPriority
  ;extern SDL_SetRenderDrawColor
  ;extern SDL_RenderClear
  ;extern SDL_RenderPresent
  
  
  ;SDL.h
  extern SDL_Init
  extern SDL_InitSubSystem
  extern SDL_Quit
  extern SDL_QuitSubSystem
  extern SDL_WasInit
  
  
  ;SDL_cpuinfo.h
  extern SDL_HasRDTSC
  extern SDL_HasMMX
  extern SDL_HasMMXExt
  extern SDL_Has3DNow
  extern SDL_Has3DNowExt
  extern SDL_HasSSE
  extern SDL_HasSSE2
  extern SDL_HasAltiVec
  
  ;SDL_version.h
  extern SDL_Linked_Version
  
  
  
  extern SDL_Delay
  extern SDL_PollEvent
 
 
  extern SDL_SetVideoMode
  extern SDL_UpdateRect
  extern SDL_FillRect
  
  extern SDL_WM_SetCaption
  
  ;libc functions
  extern printf
  
  ;some good strings
  string _newline, 10
  string _color_red, 27, "[0;31m"
  string _color_green, 27, "[0;32m"
  string _color_yellow, 27, "[0;33m"
  string _color_blue, 27, "[0;34m"
  string _color_purple, 27, "[0;35m"
  string _color_cyan, 27, "[0;36m"
  string _color_normal, 27,"[0;37m"
  
  string _color_bold_red, 27, "[1;31m"
  string _color_bold_green, 27, "[1;32m"
  string _color_bold_yellow, 27, "[1;33m"
  string _color_bold_blue, 27, "[1;34m"
  string _color_bold_purple, 27, "[1;35m"
  string _color_bold_cyan, 27, "[1;36m"
  string _color_bold_normal, 27,"[1;37m"
  
  %macro SDL_Error 0
    cmp eax, 0
    je %%end
    call printf, _color_red
    add esp, 4
    call SDL_GetError
    call printf, eax
    add esp, 4

    call printf, _color_normal
    add esp, 4
    call printf, _newline
    add esp, 4
    call SDL_ClearError
  %%end:
  %endmacro
  
    %macro SDL_Error_NULL 0
    cmp eax, 0
    jne %%end
    call printf, _color_red
    add esp, 4
    call SDL_GetError
    call printf, eax
    add esp, 4

    call printf, _color_normal
    add esp, 4
    call printf, _newline
    add esp, 4
    call SDL_ClearError
  %%end:
  %endmacro
  
  ;-----------------------VIDEO STRUCTS------------------------------
  struc SDL_Rect
    .x: resw 1
    .y: resw 1
    .w: resw 1
    .h: resw 1
  endstruc
  
  struc SDL_Color
    .r: resb 1
    .g: resb 1
    .b: resb 1	
    .unused: resb 1
  endstruc
  
  struc SDL_Pallete
    .ncolors: resw 1
    .colors: resb 4 ; SDL_Color*
  endstruc
  
  struc SDL_PixelFormat
    .pallete: resb SDL_Pallete_size
    .BitsPerPixel: resb 1
    .BytesPerPixel: resb 1
    .Rloss: resb 1
    .Gloss: resb 1
    .Bloss: resb 1
  endstruc
  
