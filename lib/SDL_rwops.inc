%ifndef SDL_RWOPS_INC
%define SDL_RWOPS_INC

; SDL_rwops.inc

;Structure is missing because I'm stupid (sorry)

  extern SDL_RWFromFile
  extern SDL_RWFromFP
  extern SDL_RWFromMem
  extern SDL_RWFromConstMem
  extern SDL_AllocRW
  extern SDL_FreeRW
  
  extern SDL_ReadLE16 
  extern SDL_ReadBE16 
  extern SDL_ReadLE32 
  extern SDL_ReadBE32 
  extern SDL_ReadLE64 
  extern SDL_ReadBE64 

  extern SDL_WriteLE16 
  extern SDL_WriteBE16 
  extern SDL_WriteLE32 
  extern SDL_WriteBE32 
  extern SDL_WriteLE64 
  extern SDL_WriteBE64 
  
%endif