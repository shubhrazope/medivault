
package com.medivault.model;

public class AccessLog {

    private String uid;
    private String accessStatus;
    private String timestamp;

    public AccessLog(String uid, String accessStatus, String timestamp) {
        this.uid = uid;
        this.accessStatus = accessStatus;
        this.timestamp = timestamp;
    }

    // Getters

    public String getUid() {
        return uid;
    }

    public String getAccessStatus() {
        return accessStatus;
    }

    public String getTimestamp() {
        return timestamp;
    }
}
