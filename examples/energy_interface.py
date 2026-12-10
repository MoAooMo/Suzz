"""Energy policy interface for Algorithm 2."""

from abc import ABC, abstractmethod


class EnergyPolicy(ABC):
    """Supply the exploration coefficient and the current scheduling phase."""

    @abstractmethod
    def exploration_coefficient(self, found_paths: int, executions: int) -> float:
        """Return the coefficient k defined by an energy policy."""
        raise NotImplementedError

    @abstractmethod
    def in_exploitation(self) -> bool:
        """Report whether the policy has entered exploitation."""
        raise NotImplementedError
