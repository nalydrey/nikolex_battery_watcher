/*
 * battery_watcher.cpp
 *
 *  Created on: Oct 30, 2025
 *      Author: Oleksiy
 */
#include "battery_watcher.hpp"

using namespace nikolex;

BatteryWatcher::BatteryWatcher(ValueResource* val): registerData(val){



	registerData->onReadingComplete([](uint32_t val, void* ctx){
		BatteryWatcher* self = (BatteryWatcher*) ctx;

		self->raw = val;
		self->percentage = mapRange(val, self->_emptyBatteryValue, self->_fullBatteryValue, 0, 100);
		if(self->percentage > 100) self->percentage = 100;
		if(self->percentage < 0) self->percentage = 0;

	self->voltage = (val/4096)*self->refVoltage*((self->r1+self->r2)/self->r2)*self->correctCoefficient;

	self->finish();
	}, this);
}

void BatteryWatcher::setPercentageParams(uint32_t emptyBatteryValue, uint32_t fullBatteryValue){
	_emptyBatteryValue = emptyBatteryValue;
	_fullBatteryValue = fullBatteryValue;
}

void BatteryWatcher::setVoltageDeviderResistors(uint32_t resistor1, uint32_t resistor2){
	r1 = resistor1;
	r2 = resistor2;
}

void BatteryWatcher::setCorrectCoefficient(float val){
	correctCoefficient = val;
}

void BatteryWatcher::setRefVoltage(float val){
	refVoltage = val;
}

void BatteryWatcher::read() {
	registerData->read();
}

void BatteryWatcher::onReadingComplete(void(* callback)(Event), void * userData){
	onReadingCompleteCb = callback;
	ctx = userData;
}


void BatteryWatcher::finish(){
	Event e;

	e.percentage = percentage;
	e.voltage = voltage;
	e.raw = raw;
	e.userData = ctx;

	if(onReadingCompleteCb) onReadingCompleteCb(e);
}



