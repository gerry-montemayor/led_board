.section .text
.global loop_3cycles
.type loop_3cycles %function
.global set_led
.type set_led %function

.equ PSOR, 0x400FF104
.equ PCOR, 0x400FF108
.equ pin_3_mask, 0x8

loop_3cycles:
	SUB R0, R0, #1
	BNE loop_3cycles
	BX LR

set_led:
	PUSH {R1-R4, LR}
	MOV R1, #24
	LDR R2, =pin_3_mask
	LDR R3, =PSOR
	LDR R4, =PCOR

	// Get rid of unnecessary bits
	LSL R0, R0, #8

color_loop:
	CMP R1, #0
	BEQ end

	LSL R0, #1
	BCS transmit_1
	BCC transmit_0

transmit_1:
	STR R2, [R3]
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	STR R2, [R4]
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	B return_loop

transmit_0:
	STR R2, [R3]
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	STR R2, [R4]
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	B return_loop

return_loop:
	SUB R1, R1, #1
	B color_loop

end:
	POP {R1-R4, PC}
