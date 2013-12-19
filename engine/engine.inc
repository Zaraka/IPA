%ifndef ENGINE
%define ENGINE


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
  
%endif