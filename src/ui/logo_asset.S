.section .rodata
.balign 16
.global soraos_logo_start
.type soraos_logo_start,@object
soraos_logo_start:
.incbin "assets/soraos-logo.rgba"
.global soraos_logo_end
soraos_logo_end:
.section .note.GNU-stack,"",@progbits
