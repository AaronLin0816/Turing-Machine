; This program calculates the multiplication of the number of a and b.
#Q = {start,s0,s1,s2,s3,s0_v,s1_v,s2_v,s3_v,s0_v,fault_no,fault_start,fault_end,fault_mid,out1,out2,out3,out4,out5,out6,out7,out8,out9,out10,out11,out12,out13,ac,ac0,ac1,ac2,ac3,ac_end}

#S = {a,b}

#G = {a,b,c,_,I,l,e,g,a,n,p,u,t}

#q0 = start

#B = _

#F = {ac}

#N = 2

; the transition functions
; Check if the input is right.
start a_ ** r* s0
start b_ ** ** fault_start
start __ ** ** fault_no
s0 a_ ** r* s0
s0 b_ ** r* s1
s0 __ ** l* fault_end
s1 a_ ** ** fault_mid
s1 b_ ** r* s1
s1 __ ** l* s2

;the main part
s2 b_ _* l* s3
s3 b_ ** l* s3
s3 a_ *c lr s3
s3 __ ** r* s0_v

s0_v a_ ** r* s0_v
s0_v b_ ** r* s1_v
s1_v b_ ** r* s1_v
s1_v __ ** l* s2_v
s2_v b_ _* l* s3_v
s3_v b_ ** l* s3_v
s3_v a_ *c lr s3_v
s3_v __ ** r* s0_v
s0_v __ ** ** ac

;Clear the tape and output the information.
;The point is at the start and the tape is clear. 
fault_no _* I* r* out1
fault_no __ I* r* out1

;The point is at the start and the tape is not clear.
fault_start a* _* r* fault_start
fault_start a_ _* r* fault_start
fault_start b* _* r* fault_start
fault_start b_ _* r* fault_start
fault_start _* ** ** fault_no
fault_start __ ** ** fault_no

;The point is at the end and the tape is not clear.
fault_end a* _* l* fault_end
fault_end a_ _* l* fault_end
fault_end b* _* l* fault_end
fault_end b_ _* l* fault_end
fault_end _* ** r* fault_start
fault_end __ ** r* fault_start

;The point is in the middle and the tape is not clear.
fault_mid a* ** r* fault_mid
fault_mid a_ ** r* fault_mid
fault_mid b* ** r* fault_mid
fault_mid b_ ** r* fault_mid
fault_mid _* ** l* fault_end
fault_mid __ ** l* fault_end

;The tape is clear and start to output.
out1 _* l* r* out2
out1 __ l* r* out2

out2 _* l* r* out3
out2 __ l* r* out3

out3 _* e* r* out4
out3 __ e* r* out4

out4 _* g* r* out5
out4 __ g* r* out5

out5 _* a* r* out6
out5 __ a* r* out6

out6 _* l* r* out7
out6 __ l* r* out7

out7 _* _* r* out8
out7 __ _* r* out8

out8 _* I* r* out9
out8 __ I* r* out9

out9 _* n* r* out10
out9 __ n* r* out10

out10 _* p* r* out11
out10 __ p* r* out11

out11 _* u* r* out12
out11 __ u* r* out12

out12 _* t* r* out13
out12 __ t* r* out13

;Output the stirng of c.
ac __ ** ll ac0
ac0 ac ** ll ac0
ac0 _c ** *l ac0
ac0 a_ ** l* ac0
ac0 __ ** rr ac1
ac1 ac c* rr ac1
ac1 a_ __ r* ac2
ac2 a_ __ r* ac2
ac2 __ ** ** ac_end
ac1 _c c* rr ac3
ac3 _c c* rr ac3
ac3 __ ** ** ac_end
