
package com.medivault.model;

public class SensorData {

    private double temperature;
    private double humidity;
    private String doorStatus;
    private String lockStatus;

    public SensorData(double temperature, double humidity,
                      String doorStatus, String lockStatus) {

        this.temperature = temperature;
        this.humidity = humidity;
        this.doorStatus = doorStatus;
        this.lockStatus = lockStatus;
    }

    public double getTemperature() {
        return temperature;
    }

    public double getHumidity() {
        return humidity;
    }

    public String getDoorStatus() {
        return doorStatus;
    }

    public String getLockStatus() {
        return lockStatus;
    }
}
