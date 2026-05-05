# FW Whitelist Addition Request - Process Flowchart

## Overview

This document describes the process for adding a new device firmware module to the
FW Upgrade Service whitelist. The process involves two teams:

- **FW Upgrade Service Team**: Provides the upgrade platform and manages the whitelist
- **FW Device Team**: Develops firmware modules for specific devices

## Flowchart (Mermaid)

```mermaid
flowchart TD
    Start([Start]) --> Doc

    Doc["FW Upgrade Service Team<br/>provides development &<br/>testing guidelines"]
    Doc --> Dev

    Dev["FW Device Developer<br/>develops device firmware library"]
    Dev --> TestDev

    TestDev["FW Device Developer<br/>performs BM testing & unit testing"]
    TestDev --> Jira

    Jira["FW Device Developer<br/>creates JIRA request<br/>(device info + test results)"]
    Jira --> Review

    Review["FW Upgrade Service Team<br/>reviews & verifies<br/>submitted information"]
    Review --> ReviewOK

    ReviewOK{"Information<br/>complete & valid?"}
    ReviewOK -- Yes --> Whitelist
    ReviewOK -- No --> FeedbackInfo

    FeedbackInfo["FW Upgrade Service Team<br/>sends feedback<br/>(incomplete/invalid info)"]
    FeedbackInfo --> FixInfo

    FixInfo["FW Device Developer<br/>fixes & resubmits information"]
    FixInfo --> Review

    Whitelist["FW Upgrade Service Team<br/>adds device to whitelist"]
    Whitelist --> Validate

    Validate["FW Upgrade Service Team<br/>runs validation tests"]
    Validate --> ValidateOK

    ValidateOK{"Validation<br/>successful?"}
    ValidateOK -- Yes --> Release
    ValidateOK -- No --> ErrorType

    ErrorType{"Error caused by<br/>Device or Service?"}
    ErrorType -- Device --> FeedbackDevErr
    ErrorType -- Service --> FixService

    FeedbackDevErr["FW Upgrade Service Team<br/>sends device error feedback"]
    FeedbackDevErr --> FixDevice

    FixDevice["FW Device Developer<br/>fixes firmware & resubmits"]
    FixDevice --> Whitelist

    FixService["FW Upgrade Service Team<br/>fixes service-side issue"]
    FixService --> Validate

    Release["FW Upgrade Service Team<br/>creates release image &<br/>notifies Developer"]
    Release --> Done([Done])

    style Doc fill:#4A90D9,color:#fff
    style Review fill:#4A90D9,color:#fff
    style Whitelist fill:#4A90D9,color:#fff
    style Validate fill:#4A90D9,color:#fff
    style FeedbackInfo fill:#E74C3C,color:#fff
    style FeedbackDevErr fill:#E74C3C,color:#fff
    style Release fill:#4A90D9,color:#fff
    style FixService fill:#4A90D9,color:#fff

    style Dev fill:#50B86C,color:#fff
    style TestDev fill:#50B86C,color:#fff
    style Jira fill:#50B86C,color:#fff
    style FixInfo fill:#50B86C,color:#fff
    style FixDevice fill:#50B86C,color:#fff

    style ReviewOK fill:#F5A623,color:#fff
    style ValidateOK fill:#F5A623,color:#fff
    style ErrorType fill:#F5A623,color:#fff

    style Start fill:#7B8A8B,color:#fff
    style Done fill:#7B8A8B,color:#fff
```

## Process Steps

### Phase 1: Preparation
1. **FW Upgrade Service Team** provides development and testing guidelines/documentation to the Device Team.

### Phase 2: Development & Testing
2. **FW Device Developer** develops the device firmware library following the provided guidelines.
3. **FW Device Developer** performs comprehensive testing:
   - BM (Board-level/Module) testing
   - Unit testing

### Phase 3: Whitelist Addition Request
4. **FW Device Developer** creates a JIRA request containing:
   - Device information (model, product, specifications)
   - BM test results
   - Unit test results
   - Any other required documentation

### Phase 4: Review & Verification
5. **FW Upgrade Service Team** reviews and verifies all submitted information.
6. If any information is incomplete or invalid:
   - Service Team sends feedback to the Device Developer
   - Device Developer fixes and resubmits
   - Review cycle repeats until all information is satisfactory

### Phase 5: Whitelist Addition & Validation
7. **FW Upgrade Service Team** adds the device to the whitelist.
8. **FW Upgrade Service Team** runs validation tests.
9. If validation fails:
   - **Device error**: Service Team sends error feedback; Device Developer fixes and resubmits (returns to whitelist addition step)
   - **Service error**: Service Team fixes the service-side issue and re-runs validation

### Phase 6: Release
10. Once all validations pass successfully, **FW Upgrade Service Team** creates a release image and notifies the Device Developer.

## Color Legend

| Color | Team/Role |
|-------|-----------|
| 🔵 Blue | FW Upgrade Service Team actions |
| 🟢 Green | FW Device Team actions |
| 🟠 Orange | Decision points |
| 🔴 Red | Error / Feedback nodes |
| ⚪ Gray | Start / End |

## Graphviz Source

The flowchart source is available as a Graphviz DOT file: [`fw_whitelist_addition_flowchart.dot`](fw_whitelist_addition_flowchart.dot)

To render it:
```bash
dot -Tpng docs/fw_whitelist_addition_flowchart.dot -o docs/fw_whitelist_addition_flowchart.png
dot -Tsvg docs/fw_whitelist_addition_flowchart.dot -o docs/fw_whitelist_addition_flowchart.svg
```
