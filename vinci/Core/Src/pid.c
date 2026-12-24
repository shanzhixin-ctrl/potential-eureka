#include "pid.h"

void pid_init_r(PID*p,float Kp,float Ki,float Kd,float inv_max_out,float out_max_out)
{
p->Kd =Kd;
	p->Ki =Ki;
	p->Kp=Kp;
	p->set =0;
	p->last_err =0;
	p->inv =0;
p->out_max_out =out_max_out ;
	p->inv_max_out =inv_max_out ;
}
void pid_init_l(PID*p,float Kp,float Ki,float Kd,float inv_max_out,float out_max_out)
{
p->Kd =Kd;
	p->Ki =Ki;
	p->Kp=Kp;
	p->set =0;
	p->last_err =0;
	p->inv =0;
p->out_max_out =out_max_out ;
	p->inv_max_out =inv_max_out ;
}



float pid_update_r(PID*p,float measure,float dt)
{
if(p==0)return 0;
if(dt<=0)return 0;
    p->err=p->set-measure;
p->inv+=p->err*dt;
if(p->inv>=p->inv_max_out||p->inv<=-p->inv_max_out)
{
p->inv>0?(p->inv=p->inv_max_out):(p->inv=-(p->inv_max_out));
}
p->out=p->Kp*p->err + p->Ki*p->inv + p->Kd*((p->err-p->last_err)/dt);
if(p->out>=p->out_max_out||p->out<=-p->out_max_out)
{
    p->out>0?(p->out=p->out_max_out):(p->out=-(p->out_max_out));
}
p->last_err=p->err;
    return p->out;
}
float pid_update_l(PID*p,float measure,float dt)
{
if(p==0)return 0;
if(dt<=0)return 0;
    p->err=p->set-measure;
p->inv+=p->err*dt;
if(p->inv>=p->inv_max_out||p->inv<=-p->inv_max_out)
{
p->inv>0?(p->inv=p->inv_max_out):(p->inv=-(p->inv_max_out));
}
p->out=p->Kp*p->err + p->Ki*p->inv + p->Kd*((p->err-p->last_err)/dt);
if(p->out>=p->out_max_out||p->out<=-p->out_max_out)
{
    p->out>0?(p->out=p->out_max_out):(p->out=-(p->out_max_out));
}
p->last_err=p->err;
    return p->out;
}