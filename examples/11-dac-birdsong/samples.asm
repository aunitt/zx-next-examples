; Keep the number of bytes alongside each sample so you can replace the
; raw files without editing the C code. BINARY includes no header bytes.
SECTION rodata_user
PUBLIC _call_pcm, _reply_pcm, _call_size, _reply_size
_call_pcm:
    BINARY "call.raw"
_reply_pcm:
    BINARY "reply.raw"
_call_size:
    defw _reply_pcm - _call_pcm
_reply_size:
    defw _call_size - _reply_pcm
