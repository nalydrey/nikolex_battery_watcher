/*
 * voltmeter.hpp
 *
 *  Created on: Oct 28, 2025
 *      Author: Oleksiy
 */

#ifndef BATTERY_WATCHER_VOLTMETER_HPP_
#define BATTERY_WATCHER_VOLTMETER_HPP_

#include "../interfaces/value_resource.hpp"
#include "../utils/functions/functions.h"

namespace nikolex {

class BatteryWatcher: public Reader {

public:
	struct Event{
		uint8_t percentage;
		float voltage;
		uint32_t raw;
		void * userData;
	};

private:
	uint32_t r1;
	uint32_t r2;
	float correctCoefficient = 1;
	uint32_t _emptyBatteryValue;
	uint32_t _fullBatteryValue;
	uint8_t percentage;
	uint32_t raw;
	float refVoltage;
	float voltage;
	ValueResource* registerData;

	void(* onReadingCompleteCb)(Event);
	void * ctx;

	void finish();
public:
	BatteryWatcher(ValueResource* val);
	void setPercentageParams(uint32_t emptyBatteryValue, uint32_t fullBatteryValue);
	void setVoltageDeviderResistors(uint32_t resistor1, uint32_t resistor2);
	void setCorrectCoefficient(float val);
	void setRefVoltage(float val);
	virtual void read() override;
	void onReadingComplete(void(* callback)(Event), void * userData);

};

}


#endif /* BATTERY_WATCHER_VOLTMETER_HPP_ */
