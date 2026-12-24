#ifndef _PID_H
#define _PID_H

typedef struct {
float err;
float Kp,Ki,Kd;
	float last_err;
	float set;
	
	float inv;
	float inv_max_out;
	float out;
	float out_max_out;
}PID;
void pid_init_r(PID*p,float Kp,float Ki,float Kd,float inv_max_out,float out_max_out);
void pid_init_l(PID*p,float Kp,float Ki,float Kd,float inv_max_out,float out_max_out);
float pid_update_l(PID*p,float measure,float dt);
float pid_update_r(PID*p,float measure,float dt);
#endif 