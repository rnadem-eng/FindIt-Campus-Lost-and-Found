# FindIt | Initial plan

Pathway B, original project. A campus desk worker has a lost item description and several found reports. The goal is to narrow down what to inspect first without treating a match as proof of ownership.

The first release will run locally in a C++23 terminal. A worker can report an item, search open reports, rank candidates by report ID and close a confirmed pair. Use a hash table for ID lookup and implement a weighted comparison and merge sort for ranking. Keep reports in a local file between sessions.

## Success criteria

- A black wallet found in the same place on the same day scores 100. Changing only the location gives 80. Higher scores come first, then smaller IDs.
- Exclude same-side, different-category and closed reports. Reject invalid returns without changing either record.
- Closing a pair survives a restart. Invalid input and unknown IDs leave data intact.

## Milestones

1. Build and check the matching engine.
2. Add the terminal workflow and persistent storage.
3. Run repeatable cases, capture a walkthrough and document limitations.

A future web interface could let students submit reports from their phones. Keep that outside this release.

This plan was prepared by me and structured with ChatGPT before generating the implementation. (Last semester I lost my wallet in the classroom and found back with big hustle)
