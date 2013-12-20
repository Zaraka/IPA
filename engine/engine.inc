%ifndef ENGINE_INC
%define ENGINE_INC

;ENUM_OBJECT_TYPE
  OBJECT_UNKNOWN equ 0
  OBJECT_ROCKET equ 1
  OBJECT_BALL equ 2
  OBJECT_COUNTER equ 3

  ;to store all game objects
  struc object
    .pos: resb SDL_Rect_size
    .velX: resd 1 
    .velY: resd 1
    .funcDraw: resd 1 ;void*
    .funcUpdate: resd 1 ;void*
    .funcInit: resd 1 ;void* this function should be called first!
    .funcDestroy: resd 1 ;void* this function should be called last
    .type: resb 1 ;byte enum
    .surface: resd 1 ;SDL_Surface*
    .data: resd 1 ;void*
  endstruc
  
  struc score
    .player1: resb 1
    .player2: resb 1
  endstruc
  
initGlobals:
  SDL_LoadBMP number0
  mov [surfNum0], eax
  SDL_LoadBMP number1
  mov DWORD [surfNum1], eax
  SDL_LoadBMP number2
  mov DWORD [surfNum2], eax
  SDL_LoadBMP number3
  mov DWORD [surfNum3], eax
  SDL_LoadBMP number4
  mov DWORD [surfNum4], eax
  SDL_LoadBMP number5
  mov DWORD [surfNum5], eax
  SDL_LoadBMP number6
  mov DWORD [surfNum6], eax
  SDL_LoadBMP number7
  mov DWORD [surfNum7], eax
  SDL_LoadBMP number8
  mov DWORD [surfNum8], eax
  SDL_LoadBMP number9
  mov DWORD [surfNum9], eax
  ret
  
destroyGlobals:
  call SDL_FreeSurface, [surfNum0]
  mov [surfNum0], dword 0
  call SDL_FreeSurface, [surfNum1]
  mov [surfNum1], dword 0
  call SDL_FreeSurface, [surfNum2]
  mov [surfNum2], dword 0
  call SDL_FreeSurface, [surfNum3]
  mov [surfNum3], dword 0
  call SDL_FreeSurface, [surfNum4]
  mov [surfNum4], dword 0
  call SDL_FreeSurface, [surfNum5]
  mov [surfNum5], dword 0
  call SDL_FreeSurface, [surfNum6]
  mov [surfNum6], dword 0
  call SDL_FreeSurface, [surfNum7]
  mov [surfNum7], dword 0
  call SDL_FreeSurface, [surfNum8]
  mov [surfNum8], dword 0
  call SDL_FreeSurface, [surfNum9]
  mov [surfNum9], dword 0
  ret
  
initCounter1:
  mov eax, [surfNum0]
  mov DWORD [counter1 + object.surface], eax
  ret

initCounter2:
  mov eax, [surfNum0]
  mov DWORD [counter2 + object.surface], eax
  ret
  
initRocket1:	;initRocket()
  SDL_LoadBMP imgrocket
  mov DWORD [rocket1 + object.surface], eax
   
  mov DWORD [rocket1 + object.funcUpdate], updateRocket1
  
  mov DWORD [rocket1 + object.funcDestroy], destroyRocket1
  
  ret  
  
initRocket2:	;initRocket()
  SDL_LoadBMP imgrocket
  mov DWORD [rocket2 + object.surface], eax
  
  mov DWORD [rocket2 + object.funcUpdate], updateRocket2
  
  mov DWORD [rocket2 + object.funcDestroy], destroyRocket2
  
  ret

initBall:
  SDL_LoadBMP imgball
  mov DWORD [ball + object.surface], eax  
  
  mov DWORD [ball + object.funcUpdate], updateBall
  
  mov DWORD [rocket2 + object.funcDestroy], destroyBall
  
  ret
  
destroyRocket1:
  call SDL_FreeSurface, [rocket1 + object.surface]
  ret
  
destroyRocket2:
  call SDL_FreeSurface, [rocket2 + object.surface]
  ret  
  
destroyBall:
  call SDL_FreeSurface, [ball + object.surface]
  ret  
  
updateRocket1:
  mov eax, [rocket1 + object.pos + SDL_Rect.x]
  add eax, [rocket1 + object.velX]
  mov [rocket1 + object.pos + SDL_Rect.x], eax
  
  mov eax, [rocket1 + object.pos + SDL_Rect.y]
  add eax, [rocket1 + object.velY]
  mov [rocket1 + object.pos + SDL_Rect.y], eax
  cmp [rocket1 + object.pos + SDL_Rect.y], word 432
  jb _endUpdateRocket1
  mov [rocket1 + object.pos + SDL_Rect.y], word 432
_endUpdateRocket1:
  cmp [rocket1 + object.pos + SDL_Rect.y], word 5
  ja _endUpdateRocket1Next
  mov [rocket1 + object.pos + SDL_Rect.y], word 5

_endUpdateRocket1Next:  
  ret

updateRocket2:
  mov eax, [rocket2 + object.pos + SDL_Rect.x]
  add eax, [rocket2 + object.velX]
  mov [rocket2 + object.pos + SDL_Rect.x], eax

  mov eax, [rocket2 + object.pos + SDL_Rect.y]
  add eax, [rocket2 + object.velY]
  mov [rocket2 + object.pos + SDL_Rect.y], eax
  cmp [rocket2 + object.pos + SDL_Rect.y], word 432
  jb _endUpdateRocket2
  mov [rocket2 + object.pos + SDL_Rect.y], word 432
_endUpdateRocket2:
  cmp [rocket2 + object.pos + SDL_Rect.y], word 5
  ja _endUpdateRocket2Next
  mov [rocket2 + object.pos + SDL_Rect.y], word 5
_endUpdateRocket2Next:  
  
  ret
  
updateBall:

  call collisionDetection

  mov eax, [ball + object.pos + SDL_Rect.x]
  add eax, [ball + object.velX]
  mov [ball + object.pos + SDL_Rect.x], eax
  
  mov eax, [ball + object.pos + SDL_Rect.y]
  add eax, [ball + object.velY]
  mov [ball + object.pos + SDL_Rect.y], eax

  ret
  
checkKey:
  call SDL_PollEvent, event
  cmp eax,byte 0
  je _action
  
  cmp byte [event], byte SDL_QUIT
  je _quitLoop
  
  ;posouvani
  cmp word [event + SDL_Event.type], word SDL_KEYDOWN
  jne _NoKeyDown
  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_DOWN
  jne _presedNextUp
  mov [rocket2 + object.velY], dword 4 

_presedNextUp:  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_UP
  jne _presedNextDown
  mov [rocket2 + object.velY], dword -4 

_presedNextDown:  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_s
  jne _presedNextW 
  mov [rocket1 + object.velY], dword 4 

_presedNextW:  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_w
  jne _NoKeyDown
  mov [rocket1 + object.velY], dword -4 
  
  jmp _action
_NoKeyDown:  
cmp word [event + SDL_Event.type], word SDL_KEYUP
  jne _action  
  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_DOWN
  jne _pullNextUp
  mov [rocket2 + object.velY], dword 0 
  
_pullNextUp:
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_UP
  jne _pullNextS
  mov [rocket2 + object.velY], dword 0 
  
_pullNextS:
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_s
  jne _pullNextW
  mov [rocket1 + object.velY], dword 0

_pullNextW:  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_w
  jne _action
  mov [rocket1 + object.velY], dword 0
  
_action:
  
  jmp _endCheckUpdate

collisionDetection:
  mov bx, [ball + object.pos + SDL_Rect.x]
  add bx, 16
  cmp bx, [rocket2 + object.pos + SDL_Rect.x]
  jb _xIsOnrocket2
  mov bx, [rocket2 + object.pos + SDL_Rect.y]
  sub bx, 16
  cmp bx, [ball + object.pos + SDL_Rect.y]
  ja _xIsOnrocket2
  mov bx, [rocket2 + object.pos + SDL_Rect.y]
  add bx, 48
  cmp bx, [ball + object.pos + SDL_Rect.y]
  jb _xIsOnrocket2
  
  mov ecx, 0
  sub ecx, [ball + object.velX]
  mov [ball + object.velX], ecx
  
  mov bx, [rocket2 + object.pos + SDL_Rect.y]
  add bx, 16
  cmp bx, [ball + object.pos + SDL_Rect.y]
  ja _lessRocket2
  mov [ball + object.velY], DWORD 1
  jmp _xIsOnrocket2
_lessRocket2:
  mov [ball + object.velY], DWORD -1
_xIsOnrocket2:
  
  mov bx, [ball + object.pos + SDL_Rect.x]
  sub bx, 16
  cmp bx, [rocket1 + object.pos + SDL_Rect.x]
  ja _xIsOnrocket1
  mov bx, [rocket1 + object.pos + SDL_Rect.y]
  sub bx, 16
  cmp bx, [ball + object.pos + SDL_Rect.y]
  ja _xIsOnrocket1
  mov bx, [rocket1 + object.pos + SDL_Rect.y]
  add bx, 48
  cmp bx, [ball + object.pos + SDL_Rect.y]
  jb _xIsOnrocket1  
  
  mov ecx, 0
  sub ecx, [ball + object.velX]
  mov [ball + object.velX], ecx
  
  mov bx, [rocket1 + object.pos + SDL_Rect.y]
  add bx, 16
  cmp bx, [ball + object.pos + SDL_Rect.y]
  ja _lessRocket1
  mov [ball + object.velY], DWORD 1
  jmp _xIsOnrocket1
_lessRocket1:
  mov [ball + object.velY], DWORD -1
_xIsOnrocket1: 

  mov bx, [ball + object.pos + SDL_Rect.y]
  cmp bx, 464
  jb _ballNoHitDown
  mov ebx, 0
  sub ebx, [ball + object.velY]
  mov [ball + object.velY], ebx
  mov edx, 0
  cmp edx, [ball + object.velX]
  jg _ballNoHitDownF
  add [ball + object.velX], DWORD 1
  jmp _ballNoHitTop
_ballNoHitDownF: 
  sub [ball + object.velX], DWORD 1  
_ballNoHitDown: 

  mov bx, [ball + object.pos + SDL_Rect.y]
  cmp bx, 0
  ja _ballNoHitTop
  mov ebx, 0
  sub ebx, [ball + object.velY]
  mov [ball + object.velY], ebx
  mov edx, 0
  cmp edx, [ball + object.velX]
  jl _ballNoHitTopF
  add [ball + object.velX], DWORD 1
  jmp _ballNoHitTop
_ballNoHitTopF: 
  sub [ball + object.velX], DWORD 1
_ballNoHitTop: 

  mov bx, [ball + object.pos + SDL_Rect.x]
  cmp bx, 0
  ja _ballNoHitLeft
  
  add [counter2 + object.data + score.player2], byte 1
  
  mov [ball + object.pos + SDL_Rect.x], word 312
  mov [ball + object.pos + SDL_Rect.y], word 216
  mov [ball + object.pos + SDL_Rect.w], word 16
  mov [ball + object.pos + SDL_Rect.h], word 16  
  mov [ball + object.velX], dword 3
  mov [ball + object.velY], dword -1  
  
_ballNoHitLeft: 

  mov bx, [ball + object.pos + SDL_Rect.x]
  cmp bx, 640
  jb _ballNoHitRight
  
  add [counter1 + object.data + score.player1], byte 1
  
  mov [ball + object.pos + SDL_Rect.x], word 312
  mov [ball + object.pos + SDL_Rect.y], word 216
  mov [ball + object.pos + SDL_Rect.w], word 16
  mov [ball + object.pos + SDL_Rect.h], word 16  
  mov [ball + object.velX], dword -3
  mov [ball + object.velY], dword -1  
  
_ballNoHitRight: 

  ret
  
%endif