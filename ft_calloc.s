; **************************************************************************** ;
;                                                                              ;
;                                                         :::      ::::::::    ;
;    ft_calloc                                          :+:      :+:    :+:    ;
;                                                     +:+ +:+         +:+      ;
;    By: franaivo <franaivo@student.42antananarivo  +#+  +:+       +#+         ;
;                                                 +#+#+#+#+#+   +#+            ;
;    Created: 2026/08/17 21:55:14 by franaivo          #+#    #+#              ;
;    Updated: 2026/08/17 21:55:18 by franaivo         ###   ########.fr        ;
;                                                                              ;
; **************************************************************************** ;

section .text

global ft_calloc
extern malloc
extern __errno_location

ft_calloc:
    push    rbx
    mov     rax, rdi
    mul     rsi
    jc      .overflow
    mov     rbx, rax
    mov     rdi, rax
    call    malloc wrt ..plt
    test    rax, rax
    jz      .end
    mov     rdx, rax
    mov     rdi, rax
    mov     rcx, rbx
    xor     eax, eax
    rep     stosb
    mov     rax, rdx

.end:
    pop     rbx
    ret

.overflow:
    call    __errno_location wrt ..plt
    mov     dword [rax], 12     ; errno = ENOMEM
    xor     eax, eax
    jmp     .end
