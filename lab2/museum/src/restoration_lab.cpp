#include "museum/restoration_lab.hpp"

#include <algorithm>
#include <utility>

#include "museum/book.hpp"
#include "museum/condition_report.hpp"
#include "museum/constants.hpp"
#include "museum/exceptions.hpp"
#include "museum/exhibit.hpp"
#include "museum/library.hpp"
#include "museum/publication.hpp"
#include "museum/research_project.hpp"
#include "museum/researcher.hpp"

namespace museum {

RestorationLab::RestorationLab(int capacity) : capacity_(capacity) {
    if (capacity_ <= 0) {
        throw RestorationException("restoration lab capacity must be positive");
    }
}

bool RestorationLab::AssignTask(const RestorationTask& task) {
    if (tasks_.size() >= static_cast<std::size_t>(capacity_)) {
        throw RestorationException("restoration lab is full");
    }
    const bool duplicate = std::any_of(tasks_.begin(), tasks_.end(),
                                       [&task](const RestorationTask& stored) {
                                           return stored.Id() == task.Id();
                                       });
    if (duplicate) {
        throw RestorationException("duplicate restoration task id: " + task.Id());
    }
    tasks_.push_back(task);
    return true;
}

void RestorationLab::CompleteTask(const std::string& taskId) {
    for (RestorationTask& task : tasks_) {
        if (task.Id() == taskId) {
            task.Complete();
            return;
        }
    }
    throw RestorationException("unknown restoration task: " + taskId);
}

bool RestorationLab::AddMaterial(const RestorationMaterial& material) {
    const bool duplicate = std::any_of(
        materials_.begin(), materials_.end(), [&material](const RestorationMaterial& stored) {
            return stored.Name() == material.Name();
        });
    if (duplicate) {
        return false;
    }
    materials_.push_back(material);
    return true;
}

void RestorationLab::ConsumeMaterial(const std::string& name, double amount) {
    for (RestorationMaterial& material : materials_) {
        if (material.Name() == name) {
            material.Consume(amount);
            return;
        }
    }
    throw RestorationException("unknown restoration material: " + name);
}

std::size_t RestorationLab::PendingCount() const {
    return static_cast<std::size_t>(std::count_if(
        tasks_.begin(), tasks_.end(), [](const RestorationTask& task) {
            return task.Status() != "completed";
        }));
}

double RestorationLab::TotalCost() const {
    double total = 0.0;
    for (const RestorationTask& task : tasks_) {
        total += task.Cost();
    }
    return total;
}

}  // namespace museum
