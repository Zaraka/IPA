bits 32

;include libraries
%include 'lib/SDL.inc'
%include 'engine/engine.inc'

  global main
  
[SECTION .data]
 string initError, "SDL", 10
 string windowTitle, "ASM SDL"
 ;LOGs
 string log, "SDL in NASM", 10, "v1.0.0", 10
 ;SDL config
 string renderDriver, "SDL_RENDER_DRIVER"
 string driver, "software"
 string quitText, "Exiting", 10
 string imgrocket, "img/rocket.bmp"
 string imgball, "img/ball.bmp"
 
rocket1:
  istruc object
    at object.pos + SDL_Rect.x, dw 10
    at object.pos + SDL_Rect.y, dw 200
    at object.pos + SDL_Rect.w, dw 16
    at object.pos + SDL_Rect.h, dw 48
    at object.velX, dd 0
    at object.velY, dd 0
    at object.type, db 1
  iend
  
  

  
rocket2:
  istruc object
    at object.pos + SDL_Rect.x, dw 614
    at object.pos + SDL_Rect.y, dw 200
    at object.pos + SDL_Rect.w, dw 16
    at object.pos + SDL_Rect.h, dw 48
    at object.velX, dd 0
    at object.velY, dd 0
    at object.type, db 1
  iend 
  
ball:
  istruc object
    at object.pos + SDL_Rect.x, dw 312
    at object.pos + SDL_Rect.y, dw 216
    at object.pos + SDL_Rect.w, dw 16
    at object.pos + SDL_Rect.h, dw 16
    at object.velX, dd 3
    at object.velY, dd 0
    at object.type, db 2
  iend 
  
screenRect:
 istruc SDL_Rect
  at SDL_Rect.x, dw 0
  at SDL_Rect.y, dw 0
  at SDL_Rect.w, dw 640
  at SDL_Rect.h, dw 480
 iend
 
event:
  istruc SDL_Event
    at SDL_Event.type, db 0
    at SDL_Event.active, db 0
    at SDL_Event.key, db 0
    at SDL_Event.motion, db 0
    at SDL_Event.button, db 0
    at SDL_Event.jaxis, db 0
    at SDL_Event.jball, db 0
    at SDL_Event.jhat, db 0
    at SDL_Event.jbutton, db 0
    at SDL_Event.resize, db 0
    at SDL_Event.expose, db 0
    at SDL_Event.quit, db 0
    at SDL_Event.user, db 0
    at SDL_Event.sysqm, db 0
  iend
 
 
[SECTION .bss]
 hScreen resd 1 
[SECTION .text]
main:
  call printf, log
  
  call SDL_Init, SDL_INIT_VIDEO
  SDL_Error
 
  call SDL_SetVideoMode, 640, 480, 8, SDL_DOUBLEBUF
  mov [hScreen], eax
  SDL_Error_NULL 
 
  call SDL_WM_SetCaption, windowTitle, 0
  call SDL_FillRect, [hScreen], screenRect, 1000
    
   mov DWORD [rocket1 + object.funcInit], initRocket1
   mov DWORD [rocket2 + object.funcInit], initRocket2
   mov DWORD [ball + object.funcInit], initBall
   
   call [rocket1 + object.funcInit]
   call [rocket2 + object.funcInit]
   call [ball + object.funcInit]
   
  ;jmp _quitLoop
_mainLoop:
  call SDL_PollEvent, event
  cmp eax,byte 0
  je _noEvents
  
  ;posouvani
  

  
  cmp byte [event], byte SDL_QUIT
  je _quitLoop
  
  _noEvents:
  
  call [rocket1 + object.funcUpdate]
  call [rocket2 + object.funcUpdate]
  call [ball + object.funcUpdate]  
  
  call SDL_FillRect, [hScreen], screenRect, 0
  
  call SDL_UpperBlit, [rocket1 + object.surface], 0, [hScreen], rocket1 + object.pos
  SDL_Error
  call SDL_UpperBlit, [rocket2 + object.surface], 0, [hScreen], rocket2 + object.pos
  SDL_Error
  call SDL_UpperBlit, [ball + object.surface], 0, [hScreen], ball + object.pos
  SDL_Error  
  
  call SDL_Delay, 16
  call SDL_Flip, [hScreen],0,0,0,0
  ;call SDL_UpdateRect, [hScreen],0,0,0,0


  jmp _mainLoop
_quitLoop:
  call printf, quitText
  
  call SDL_Quit
  
  ret ;main

initRocket1:	;initRocket()
  SDL_LoadBMP imgrocket
  mov DWORD [rocket1 + object.surface], eax
   
  mov DWORD [rocket1 + object.funcUpdate], updateRocket1
  
  ret  
  
initRocket2:	;initRocket()
  SDL_LoadBMP imgrocket
  mov DWORD [rocket2 + object.surface], eax
  
  mov DWORD [rocket2 + object.funcUpdate], updateRocket2
  
  ret

initBall:
  SDL_LoadBMP imgball
  mov DWORD [ball + object.surface], eax  
  
  mov DWORD [ball + object.funcUpdate], updateBall
  
  ret
  
updateRocket1:
  mov eax, [rocket1 + object.pos + SDL_Rect.x]
  add eax, [rocket1 + object.velX]
  mov [rocket1 + object.pos + SDL_Rect.x], eax
  
  mov eax, [rocket1 + object.pos + SDL_Rect.y]
  add eax, [rocket1 + object.velY]
  mov [rocket1 + object.pos + SDL_Rect.y], eax

  ret

updateRocket2:
  mov eax, [rocket2 + object.pos + SDL_Rect.x]
  add eax, [rocket2 + object.velX]
  mov [rocket2 + object.pos + SDL_Rect.x], eax
  
  mov eax, [rocket2 + object.pos + SDL_Rect.y]
  add eax, [rocket2 + object.velY]
  mov [rocket2 + object.pos + SDL_Rect.y], eax

  ret
  
updateBall:

  mov eax, [ball + object.pos + SDL_Rect.x]
  add eax, [ball + object.velX]
  mov [ball + object.pos + SDL_Rect.x], eax
  
  mov eax, [ball + object.pos + SDL_Rect.y]
  add eax, [ball + object.velY]
  mov [ball + object.pos + SDL_Rect.y], eax

  ret