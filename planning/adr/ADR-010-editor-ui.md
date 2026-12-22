# ADR-010: Dear ImGui docking for editor, separate retained game UI

**Status:** Proposed  
**Decision:** Use Dear ImGui docking branch as the initial editor UI foundation behind MEngine panel/command interfaces. Build game UI as a separate retained-mode widget/layout system rendered through the engine.

**Alternatives:** Qt editor UI (mature docking/accessibility but larger dependency and separate UI stack); custom immediate-mode GUI (high schedule risk); use ImGui for shipped game UI (not a complete retained/game UI solution).

**Consequences:** Pin a tested docking revision. Editor panels use MEngine-owned abstractions so the UI library can be changed later. Game UI needs independent layout, navigation, localization and accessibility tests.
