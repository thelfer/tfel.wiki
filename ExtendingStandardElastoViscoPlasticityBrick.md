# Extending the `StandardElastoViscoPlasticity` brick

## Adding a stress criterion

Introducing a new stress criterion in the
`StandardElastoViscoPlasticity` brick has two main steps:

- Extending the `TFEL/Material` library.
- Extending the `TFELMFront` library.

### Extending the `TFEL/Material` library

#### Template files

We recommend that you use the following template files:

- [`YieldCriterionTemplate.hxx`](cxx/YieldCriterionTemplate.hxx)
- [`YieldCriterionTemplate.ixx`](cxx/YieldCriterionTemplate.ixx)
- [`YieldCriterionTest.mfront`](mfront/YieldCriterionTest.mfront)

The first file declares:

- A set of aliases
- A data structure holding the structure associated with the criterion.
- Three functions which allows the computation of:
  - The value of the stress criterion for the given stress state.
  - The value of the stress criterion and its first derivative for the
    given stress state.
  - The value of the stress criterion and its first and second
    derivatives for the given stress state.

The second file give a skeleton required to implement those three
functions.

Implementing a new stress criterion boils down to the following steps:

- Rename those file to explicitly indicate the name of the stress
  criterion.
- Replace the following strings by the appropriate values as described
  below:
  - `__Author__`
  - `__Name__`
  - `__StressCriterionName__`
  - `__STRESS_CRITERION_NAME__`
- Implement the three previous functions
- Test your implementation in `MFront`

#### Example of the Green criterion



### Extending the `TFELMFront` library