
package com.medivault.controller;

import com.medivault.model.Medicine;
import com.medivault.service.MedicineService;

import org.springframework.web.bind.annotation.*;

import java.util.List;

@CrossOrigin(origins = "*")
@RestController
@RequestMapping("/api/medicines")
public class MedicineController {

    private final MedicineService medicineService;

    public MedicineController(MedicineService medicineService) {
        this.medicineService = medicineService;
    }

    // Get all medicines
    @GetMapping
    public List<Medicine> getAllMedicines() {
        return medicineService.getAllMedicines();
    }

    // Add a new medicine
    @PostMapping
    public String addMedicine(@RequestBody Medicine medicine) {

        medicineService.addMedicine(medicine);

        return "Medicine added successfully!";
    }

    // Update a medicine
    @PutMapping("/{id}")
    public String updateMedicine(
            @PathVariable int id,
            @RequestBody Medicine medicine) {

        boolean updated = medicineService.updateMedicine(id, medicine);

        if (updated) {
            return "Medicine updated successfully!";
        }

        return "Medicine not found!";
    }

    // Delete a medicine
    @DeleteMapping("/{id}")
    public String deleteMedicine(@PathVariable int id) {

        boolean deleted = medicineService.deleteMedicine(id);

        if (deleted) {
            return "Medicine deleted successfully!";
        }

        return "Medicine not found!";
    }
}
