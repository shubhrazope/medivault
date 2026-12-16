
package com.medivault.service;

import com.medivault.model.SensorData;
import org.springframework.stereotype.Service;

@Service
public class SensorService {

    private SensorData sensorData = new SensorData(
            25.0,
            50.0,
            "CLOSED",
            "LOCKED"
    );

    // Get current sensor readings
    public SensorData getSensorData() {
        return sensorData;
    }

    // Update sensor readings
    public void updateSensorData(SensorData newData) {
        sensorData = newData;
    }
}
