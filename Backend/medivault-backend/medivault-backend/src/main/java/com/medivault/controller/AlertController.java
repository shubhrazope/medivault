
package com.medivault.controller;

import com.medivault.service.AlertService;
import org.springframework.web.bind.annotation.*;

import java.util.List;

@CrossOrigin(origins = "*")
@RestController
@RequestMapping("/api/alerts")
public class AlertController {

    private final AlertService alertService;

    public AlertController(AlertService alertService) {
        this.alertService = alertService;
    }

    // Get all current alerts
    @GetMapping
    public List<String> getAlerts() {
        return alertService.checkAlerts();
    }
}
