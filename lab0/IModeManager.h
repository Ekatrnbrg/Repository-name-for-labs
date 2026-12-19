#ifndef UNTITLED2_CONTRACTS_IMODEMANAGER_H
#define UNTITLED2_CONTRACTS_IMODEMANAGER_H

class IModeManager
{
public:
  virtual ~IModeManager() = default;

  virtual void NextMode() = 0;
  virtual void UpdateCurrentMode() = 0;
};

#endif // UNTITLED2_CONTRACTS_IMODEMANAGER_H
