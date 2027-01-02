; Append the mouth and bubble after the ferry. Map both pages
; of bank 17 together during startup as the bubble spans the join.
SECTION BANK_17
PUBLIC _speech_pixels
speech:
    BINARY "build/speech.bin"
defc _speech_pixels = $4000 + (speech & $3fff)
