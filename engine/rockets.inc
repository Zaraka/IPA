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
  
destroyRocket1:
  call SDL_FreeSurface, [rocket1 + object.surface]
  ret
  
destroyRocket2:
  call SDL_FreeSurface, [rocket2 + object.surface]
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