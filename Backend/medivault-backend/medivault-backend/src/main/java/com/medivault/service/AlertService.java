
package com.medivault.service;

import com.medivault.model.SensorData;
import org.springframework.stereotype.Service;

import java.util.ArrayList;
import java.util.List;

@Service
public class AlertService {

    private final SensorService sensorService;

    public AlertService(SensorService sensorService) {
        this.sensorService = sensorService;
    }

    // Check sensor readings and generate alerts
    public List<String> checkAlerts() {

        List<String> alerts = new ArrayList<>();

        SensorData data = sensorService.getSensorData();

        // Temperature checks
        if (data.getTemperature() < 18) {
            alerts.add("Temperature is too low!");
        }

        if (data.getTemperature() > 30) {
            alerts.add("Temperature is too high!");
        }

        // Humidity checks
        if (data.getHumidity() < 30) {
            alerts.add("Humidity is too low!");
        }

        if (data.getHumidity() > 60) {
            alerts.add("Humidity is too high!");
        }

        // Door check
        if ("OPEN".equalsIgnoreCase(data.getDoorStatus())) {
            alerts.add("Medicine cabinet door is open!");
        }

        return alerts;
    }
}
