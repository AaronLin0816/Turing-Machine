#Q = {start,c1,reject,accept,s1,s2,s3,reject_f,reject_a,reject_l,reject_s,reject_e,reject_end,accept_t,accept_r,accept_u,accept_e,accept_end,reject_mid}

#S = {a,b,c}

#G = {a,b,c,t,r,u,e,f,a,l,s}

#q0 = start

#B = _

#F = {accept}

#N = 2

;the transition functions

;Check if there is only a c.
start a_ ** r* start
start b_ ** r* start
start c_ ** r* c1

;There's no c.
start __ ** l* reject_mid

c1 a_ ** r* c1
c1 b_ ** r* c1

;There're too many c.
c1 c_ ** ** reject_mid

c1 __ ** l* s1
s1 a_ aa lr s1
s1 b_ bb lr s1
s1 c_ ** ll s2

;Move the point of the tape 2 to the start
reject_e
s2 a* ** l* s2
s2 b* ** l* s2
s2 _* ** r* s3

s3 aa __ rl s3
s3 bb __ rl s3
s3 ab ** ** reject
s3 ba ** ** reject
s3 a_ ** ** reject
s3 b_ ** ** reject
s3 ca ** ** reject
s3 cb ** ** reject
s3 c_ ** ** accept

;Output false.
reject_mid a* ** l* reject_mid
reject_mid a_ ** l* reject_mid
reject_mid b* ** l* reject_mid
reject_mid b_ ** l* reject_mid
reject_mid c* ** l* reject_mid
reject_mid c_ ** l* reject_mid
reject_mid _* ** r* reject
reject_mid __ ** r* reject

reject ** f* r* reject_f
reject _* f* r* reject_f
reject *_ f* r* reject_f
reject __ f* r* reject_f

reject_f ** a* r* reject_a
reject_f _* a* r* reject_a
reject_f *_ a* r* reject_a
reject_f __ a* r* reject_a

reject_a ** l* r* reject_l
reject_a _* l* r* reject_l
reject_a *_ l* r* reject_l
reject_a __ l* r* reject_l

reject_l ** s* r* reject_s
reject_l _* s* r* reject_s
reject_l *_ s* r* reject_s
reject_l __ s* r* reject_s

reject_s ** e* r* reject_e
reject_s _* e* r* reject_e
reject_s *_ e* r* reject_e
reject_s __ e* r* reject_e

reject_e a* _* r* reject_e
reject_e a_ _* r* reject_e

reject_e b* _* r* reject_e
reject_e b_ _* r* reject_e

reject_e c* _* r* reject_e
reject_e c_ _* r* reject_e

reject_e _* ** ** reject_end
reject_e __ ** ** reject_end

;Output true.
accept ** t* r* accept_t
accept _* t* r* accept_t
accept *_ t* r* accept_t
accept __ t* r* accept_t

accept_t ** r* r* accept_r
accept_t _* r* r* accept_r
accept_t *_ r* r* accept_r
accept_t __ r* r* accept_r

accept_r ** u* r* accept_u
accept_r _* u* r* accept_u
accept_r *_ u* r* accept_u
accept_r __ u* r* accept_u

accept_u ** e* r* accept_e
accept_u _* e* r* accept_e
accept_u *_ e* r* accept_e
accept_u __ e* r* accept_e

accept_e a* _* r* accept_e
accept_e a_ _* r* accept_e

accept_e b* _* r* accept_e
accept_e b_ _* r* accept_e

accept_e c* _* r* accept_e
accept_e c_ _* r* accept_e

accept_e _* ** ** accept_end
accept_e __ ** ** accept_end







