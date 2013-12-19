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
 
 presedS db 0
 presedW db 0
 presedUp db 0
 presedDown db 0
 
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
  call SDL_FillRect, [hScreen], 0, 1000
    
   mov DWORD [rocket1 + object.funcInit], initRocket1
   mov DWORD [rocket2 + object.funcInit], initRocket2
   mov DWORD [ball + object.funcInit], initBall
   
   call [rocket1 + object.funcInit]
   call [rocket2 + object.funcInit]
   call [ball + object.funcInit]
   
  ;jmp _quitLoop
_mainLoop:
  call checkKey

  
_update:
  call [rocket1 + object.funcUpdate]
  call [rocket2 + object.funcUpdate]
  call [ball + object.funcUpdate]
  
  call SDL_FillRect, [hScreen], 0, 0
  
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

