.386
.model flat
option dotname
; Keep a page-aligned address range for the recovered engine before CRT initializers.
.text$aa SEGMENT para public 'CODE'
PUBLIC _gameSpace
_gameSpace DB 200000h DUP(0)
.text$aa ENDS
END
