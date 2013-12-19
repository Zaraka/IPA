%ifndef ENGINE_INC
%define ENGINE_INC

  ;to store all game objects
  struc object
    .pos: resb SDL_Rect_size
    .velX: resd 1 
    .velY: resd 1
    .funcDraw: resd 1 ;void*
    .funcUpdate: resd 1 ;void*
    .funcInit: resd 1 ;void* this function should be called at first!
    .type: resb 1 ;byte enum
    .surface: resd 1 ;SDL_Surface*
  endstruc
  
  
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
  mov [presedDown], byte 1 

_presedNextUp:  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_UP
  jne _presedNextDown
  mov [presedUp], byte 1 

_presedNextDown:  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_s
  jne _presedNextW 
  mov [presedS], byte 1 

_presedNextW:  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_w
  jne _NoKeyDown
  mov [presedW], byte 1 
  
  jmp _action
_NoKeyDown:  
cmp word [event + SDL_Event.type], word SDL_KEYUP
  jne _action  
  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_DOWN
  jne _pullNextUp
  mov [presedDown], byte 0 
  
_pullNextUp:
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_UP
  jne _pullNextS
  mov [presedUp], byte 0 
  
_pullNextS:
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_s
  jne _pullNextW
  mov [presedS], byte 0

_pullNextW:  
  cmp word [event + SDL_Event.key + SDL_KeyboardEvent.keysym + SDL_keysym.sym], word SDLK_w
  jne _action
  mov [presedW], byte 0
  
_action:
  
  cmp [presedDown], byte 1
  jne _nextActionUp
  add [rocket2 + object.pos + SDL_Rect.y], word 5 
  cmp [rocket2 + object.pos + SDL_Rect.y], word 432
  jb _nextActionUp
  mov [rocket2 + object.pos + SDL_Rect.y], word 432
  
_nextActionUp: 
  cmp [presedUp], byte 1
  jne _nextActionS
  sub [rocket2 + object.pos + SDL_Rect.y], word 5 
  cmp [rocket2 + object.pos + SDL_Rect.y], word 0
  ja _nextActionS
  mov [rocket2 + object.pos + SDL_Rect.y], word 0
  
_nextActionS: 
  cmp [presedS], byte 1
  jne _nextActionW
  add [rocket1 + object.pos + SDL_Rect.y], word 5 
  cmp [rocket1 + object.pos + SDL_Rect.y], word 432
  jb _nextActionW
  mov [rocket1 + object.pos + SDL_Rect.y], word 432
  
 _nextActionW:
  cmp [presedW], byte 1
  jne _endCheckUpdate
  sub [rocket1 + object.pos + SDL_Rect.y], word 5 
  cmp [rocket1 + object.pos + SDL_Rect.y], word 0
  ja _endCheckUpdate
  mov [rocket1 + object.pos + SDL_Rect.y], word 0
  
_endCheckUpdate:
  ret

%endif