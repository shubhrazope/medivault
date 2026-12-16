
package com.medivault.controller;

import com.medivault.model.AccessLog;
import com.medivault.service.AccessLogService;

import org.springframework.web.bind.annotation.*;

import java.util.List;

@CrossOrigin(origins = "*")
@RestController
@RequestMapping("/api/access-logs")
public class AccessLogController {

    private final AccessLogService accessLogService;

    public AccessLogController(AccessLogService accessLogService) {
        this.accessLogService = accessLogService;
    }

    // Record a new RFID scan
    @PostMapping
    public AccessLog recordScan(@RequestBody AccessLog request) {

        return accessLogService.recordScan(request.getUid());
    }

    // Get all access logs
    @GetMapping
    public List<AccessLog> getAllLogs() {

        return accessLogService.getAllLogs();
    }
}
