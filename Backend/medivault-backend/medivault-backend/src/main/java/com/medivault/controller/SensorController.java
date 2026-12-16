
package com.medivault.controller;

import com.medivault.model.SensorData;
import com.medivault.service.SensorService;

import org.springframework.web.bind.annotation.*;

@CrossOrigin(origins = "*")
@RestController
@RequestMapping("/api/sensors")
public class SensorController {

    private final SensorService sensorService;

    public SensorController(SensorService sensorService) {
        this.sensorService = sensorService;
    }

    // Get sensor readings
    @GetMapping
    public SensorData getSensorData() {
        return sensorService.getSensorData();
    }

    // Update sensor readings
    @PutMapping
    public String updateSensorData(@RequestBody SensorData newData) {
        sensorService.updateSensorData(newData);
        return "Sensor data updated successfully!";
    }
}
