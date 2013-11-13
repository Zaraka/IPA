bits 32

;include libraries
%include 'lib/SDL.inc'
  
  global main
  
[SECTION .data]
 string initError, "SDL", 10
 string windowTitle, "ASM SDL"
 ;LOGs
 string log, "SDL in NASM", 10, "v1.0.0", 10
 ;SDL config
 string renderDriver, "SDL_RENDER_DRIVER"
 string driver, "software"
 string quitText, "Exiting"
[SECTION .bss]
 hWindow resd 1
 hRenderer resd 1
 hEventBuffer:
                        .type resd 1
                        .other resb 256
[SECTION .text]
main:
  call printf, log
  add esp, 4*1 
  
  call SDL_SetHintWithPriority, renderDriver, driver, 2
  add esp, 4*3
  
  call SDL_Init, SDL_INIT_VIDEO
  add esp, 4*1
  SDL_Error
  
  call SDL_CreateWindow, windowTitle, 0, 0, 640, 480, 0
  add esp, 4*6 
  mov [hWindow], dword eax
  SDL_Error
  
  call SDL_CreateRenderer, [hWindow], -1, SDL_RENDERER_SOFTWARE
  add esp, 4*3
  mov [hRenderer], dword eax
  SDL_Error
  
  call SDL_SetRenderDrawColor, [hRenderer], 255, 0, 0, 255
  add esp, 4*5
  SDL_Error
  
_mainLoop:
  push dword hEventBuffer
  call SDL_PollEvent
  add esp,dword 4*1
  cmp eax,dword 0
  jle _noEvents
  
  cmp dword [hEventBuffer.type], dword SDL_QUIT
  je _quitLoop
  
  ;call SDL_RenderClear, [hRenderer]
  ;add esp, dword 4*1
  ;SDL_Error
  ;---------------------TODO:DRAWING---------------
  
  call SDL_RenderPresent, [hRenderer]
  add esp, dword 4*1
  SDL_Error
_noEvents:
  jmp _mainLoop
_quitLoop:
  call printf, quitText
  add esp, 4*1
  
  
  push dword [hWindow]
  call SDL_DestroyWindow
  add esp, 4*1
  
  call SDL_Quit
  
  ret ;main
