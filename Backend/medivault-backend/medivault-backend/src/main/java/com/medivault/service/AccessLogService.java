
package com.medivault.service;

import com.medivault.model.AccessLog;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;
import java.util.List;

@Service
public class AccessLogService {

    private List<AccessLog> accessLogs = new ArrayList<>();

    // Authorized RFID card UID
    private final String authorizedUID = "01 02 03 04";

    // Record an RFID scan
    public AccessLog recordScan(String uid) {

        String accessStatus;

        // Check whether the card is authorized
        if (uid.equalsIgnoreCase(authorizedUID)) {
            accessStatus = "AUTHORIZED";
        } else {
            accessStatus = "DENIED";
        }

        // Generate current date and time
        String timestamp = LocalDateTime.now().format(
                DateTimeFormatter.ofPattern("dd-MM-yyyy HH:mm:ss")
        );

        // Create access log
        AccessLog log = new AccessLog(uid, accessStatus, timestamp);

        // Store the log
        accessLogs.add(log);

        return log;
    }

    // Get all access logs
    public List<AccessLog> getAllLogs() {
        return accessLogs;
    }
}
