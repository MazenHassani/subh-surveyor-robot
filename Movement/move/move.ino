const int r = 10; //Wheel radious (in centimeters)
const int Lx = 180; //Robot Length (in centimeters)
const int Ly = 150; //Robot Width (in centimeters)

int V[]={0, 0, 0, 0};
//enum movement {powerOnly, constantSpeed, runToPostion};

void kinematics (int velocity, int direction, int w=0)
{
	//Velocity 	= sqrt( (Vx*Vx) + (Vy*Vy) );
	//Direction = arctan ( Vy/Vx );
	//to compute Vx, Vy I solved the above equations:
	float Vx = sqrt ( (velocity*velocity) / (1 +    (tan(direction)*tan(direction)) ) );
	float Vy = sqrt ( (velocity*velocity) / (1 + (1/(tan(direction)*tan(direction)) ) ) );
	w=0;
	V[0] = ( (1/r) * (Vx - Vy - (Lx+Ly) * w) );
	V[1] = ( (1/r) * (Vx + Vy + (Lx+Ly) * w) );
	V[2] = ( (1/r) * (Vx + Vy - (Lx+Ly) * w) );
	V[3] = ( (1/r) * (Vx - Vy + (Lx+Ly) * w) );
}


#include <PRIZM.h>      // Include the PRIZM library in sketch
/*
readDCFirmware(ID#);
setExpID(ID#);
readExpID();
WDT_STOP(ID#);
ControllerEnable(ID#);
ControllerReset(ID#);
setMotorPower(ID#, motor#, power);
setMotorPowers(ID#, power1, power2);
setMotorSpeed(ID#, motor#, speed);
setMotorSpeeds(ID#, speed1, speed2);
setMotorTarget(ID#, motor#, speed, target);
setMotorTargets(ID#, speed1, target1, speed2, target2);
setMotorDegree(ID#, motor#, speed, degrees);
setMotorDegrees(ID#, speed1, degrees1, speed2, degrees2);
setMotorInvert(ID#, motor#, invert);
readMotorCurrent(ID#, motor#);
readMotorBusy(ID#, motor#);
readEncoderCount(ID#, enc#);
readEncoderDegrees(ID#, enc#);
resetEncoder(ID#, enc#);
resetEncoders(ID#);
readBatteryVoltage(ID#);
setMotorSpeedPID(ID#, P, I, D);
setMotorTargetPID(ID#, P, I, D);
*/
PRIZM mainController;
EXPANSION dcController;
void forward (int Speed, int rotation)
{
	Speed*=10;
	mainController.resetEncoders();
	dcController.resetEncoders(1);
	mainController.setMotorTargets(	Speed, +4*rotation, Speed, -4*rotation);
	dcController.setMotorTargets(1, Speed, +4*rotation, Speed, -4*rotation);
	delay(1000*(Speed/rotation));
}
void backward (int Speed, int rotation)
{
	Speed*=10;
	mainController.resetEncoders();
	dcController.resetEncoders(1);
	mainController.setMotorTargets(	Speed, -4*rotation, Speed, +4*rotation);
	dcController.setMotorTargets(1, Speed, -4*rotation, Speed, +4*rotation);
	delay(1000*(Speed/rotation));
}
void clockwise (int Speed, int rotation)
{
	Speed*=10;
	mainController.resetEncoders();
	dcController.resetEncoders(1);
	mainController.setMotorTargets(	Speed, -4*rotation, Speed, -4*rotation);
	dcController.setMotorTargets(1, Speed, -4*rotation, Speed, -4*rotation);
	delay(1000*(Speed/rotation));
}
void counterClockwise (int Speed, int rotation)
{
	Speed*=10;
	mainController.resetEncoders();
	dcController.resetEncoders(1);
	mainController.setMotorTargets(	Speed, +4*rotation, Speed, +4*rotation);
	dcController.setMotorTargets(1, Speed, +4*rotation, Speed, +4*rotation);
	delay(1000*(Speed/rotation));
}
void setup() {
	mainController.PrizmBegin();
}
void loop() {
	//forward(10,360);
	//delay(20000);
	//+-----++
	// -----
	// -----
	//++-----+
	/*mainController.setMotorTargets(	200, +1440, 200, +1440);
	dcController.setMotorTargets(1,	200, -1440, 200, -1440);
	*/
  delay (2000);
	mainController.setMotorSpeeds(200,200);
	dcController.setMotorSpeeds(1, -200,-200);
 delay(1000);
 mainController.setMotorSpeeds(0, 0);
 dcController.setMotorSpeeds(1, 0, 0);
 delay(10000);
}
