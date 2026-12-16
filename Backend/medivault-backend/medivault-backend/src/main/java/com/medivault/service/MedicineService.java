
package com.medivault.service;

import com.medivault.model.Medicine;
import org.springframework.stereotype.Service;

import java.util.ArrayList;
import java.util.List;

@Service
public class MedicineService {

    private List<Medicine> medicines = new ArrayList<>();

    public MedicineService() {

        medicines.add(new Medicine(1, "Paracetamol", 50, "2027-12-31"));
        medicines.add(new Medicine(2, "Cetirizine", 30, "2027-06-30"));
        medicines.add(new Medicine(3, "Vitamin C", 100, "2028-01-15"));
    }

    // Get all medicines
    public List<Medicine> getAllMedicines() {
        return medicines;
    }

    // Add a new medicine
    public void addMedicine(Medicine medicine) {
        medicines.add(medicine);
    }

    // Update an existing medicine
    public boolean updateMedicine(int id, Medicine updatedMedicine) {

        for (Medicine medicine : medicines) {

            if (medicine.getId() == id) {

                medicine.setName(updatedMedicine.getName());
                medicine.setQuantity(updatedMedicine.getQuantity());
                medicine.setExpiryDate(updatedMedicine.getExpiryDate());

                return true;
            }
        }

        return false;
    }

    // Delete a medicine
    public boolean deleteMedicine(int id) {

        return medicines.removeIf(medicine -> medicine.getId() == id);
    }
}
