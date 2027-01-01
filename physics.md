## Handling collision between two dynamic objects

For two dynamic AABBs in a 2D platformer, the cleanest loop is 
	overlap detection → minimum translation vector (MTV) separation → mass-weighted positional correction → impulse/velocity resolution, 
	followed by a final tilemap re-check so pushing an object doesn't shove it into a wall.

1. Overlap & Minimum Penetration
2. Positional Separation (Mass-Weighted)

invMass = 1.0f / mass  (0.0f for immovable/pinned)

If both objects have finite inverse mass split the correction proportionally

* percent (typically 0.4–0.8 per solver iteration) reduces jitter when multiple bodies stack.
* slop (e.g., 0.01f–0.05f world units) prevents micro-oscillation at resting contacts.

3. Velocity Resolution (Impulse + Platformer Tweaks)

Compute relative velocity along the contact normal so separating bodies aren't tugged together:

4. Frame Order & Platformer Gotchas
	* Run 2–4 solver iterations on dynamic–dynamic pairs when crates/enemies pile up, then re-run tilemap resolution (or squish checks) so pushed entities can't clip into solid tiles.
		This means wrapping your dynamic-vs-dynamic collision detection and resolution inside a short for loop inside a single physics frame, rather than only resolving each overlapping pair once.
		The reason is when three or more dynamic objects touch or stack (for example, the player pushing two crates into a wall, or three crates stacked vertically), resolving pairs once leaves leftover overlap.		
	* Separate "push" from "bounce": For player-vs-enemy or player-vs-crate, you often want horizontal pushing without applying full vertical impulse on head-stomps, or a one-way carry check when standing on top of a dynamic box.
	* Watch axis-flipping at corners: Pure MTV can snap from X to Y across frames if two bodies graze diagonally; clamping e = 0 on near-horizontal resting contacts helps stabilize stacks.
	* Broad phase & tunneling: Spatial hashing/grids keep pair checks cheap, and sub-stepping prevents fast projectiles or dashes from skipping past thin dynamic boxes.

In a single fixed-timestep game frame (FixedUpdate(float dt)), 
	* run moving platforms
	* movement & tilemap collision
	* dynamic–dynamic solver iterations
	* final tilemap re-snap & ground check.

Here is what the fixed frame update looks like:

~~~~ cpp
struct AABB {
    float cx, cy;
    float hw, hh;
};

struct Contact {
    bool hit = false;
    float nx = 0.0f, ny = 0.0f; // points from A toward B
    float penetration = 0.0f;
};

Contact TestAABB(const AABB& a, const AABB& b) {
    float dx = b.cx - a.cx;
    float px = (a.hw + b.hw) - std::abs(dx);
    if (px <= 0.0f) return {};

    float dy = b.cy - a.cy;
    float py = (a.hh + b.hh) - std::abs(dy);
    if (py <= 0.0f) return {};

    Contact c{true};
    if (px < py) {
        c.penetration = px;
        c.nx = (dx < 0.0f) ? -1.0f : 1.0f;
    } else {
        c.penetration = py;
        c.ny = (dy < 0.0f) ? -1.0f : 1.0f;
    }
    return c;
}

void ApplyPositionalSeparation(Entity& a, Entity& b, const Contact& c) {
    float invMassA = a.invMass;
    float invMassB = b.invMass;

    // If contact is vertical (c.ny != 0), prevent the top entity from shoving a grounded bottom entity downward
    if (c.ny > 0.0f && b.onGround) invMassB = 0.0f; // A is above B (assuming +Y is down)
    if (c.ny < 0.0f && a.onGround) invMassA = 0.0f; // B is above A

    float invMassSum = invMassA + invMassB;
    if (invMassSum <= 0.0f) return;

    const float slop = 0.02f;
    const float percent = 0.5f;
    float penetration = std::max(c.penetration - slop, 0.0f);
    if (penetration <= 0.0f) return;

    float correction = (penetration / invMassSum) * percent;

    a.pos.x -= c.nx * correction * invMassA;
    a.pos.y -= c.ny * correction * invMassA;
    b.pos.x += c.nx * correction * invMassB;
    b.pos.y += c.ny * correction * invMassB;
}

void ApplyVelocityImpulse(Entity& a, Entity& b, const Contact& c) {
    float invMassA = a.invMass;
    float invMassB = b.invMass;

    // Lock vertical mass of whichever entity is resting on the ground (+Y down)
    if (c.ny > 0.0f && b.onGround) invMassB = 0.0f;
    if (c.ny < 0.0f && a.onGround) invMassA = 0.0f;

    float invMassSum = invMassA + invMassB;
    if (invMassSum <= 0.0f) return;

    // Relative velocity of B with respect to A
    float rvx = b.vx - a.vx;
    float rvy = b.vy - a.vy;
    float velAlongNormal = rvx * c.nx + rvy * c.ny;

    // Do not resolve if objects are already moving apart
    if (velAlongNormal > 0.0f) return;

    // Restitution (bounciness): 0.0 = dead stop, 1.0 = full bounce
    float e = std::min(a.restitution, b.restitution);

    // Prevent micro-bouncing on low-speed resting contacts
    if (std::abs(velAlongNormal) < 15.0f) {
        e = 0.0f;
    }

    float j = -(1.0f + e) * velAlongNormal / invMassSum;

    a.vx -= (j * c.nx) * invMassA;
    a.vy -= (j * c.ny) * invMassA;
    b.vx += (j * c.nx) * invMassB;
    b.vy += (j * c.ny) * invMassB;
}


void ResolveDynamicPair(Entity& a, Entity& b, const Contact& c) {
    // 1. Always separate overlapping boxes (unless it's a pass-through trigger)
    ApplyPositionalSeparation(a, b, c);

    // 2. Branch velocity behavior by entity types and contact axis
    if (IsPlayerStompingEnemy(a, b, c)) {
        a.vy = -420.0f; // Fixed arcade bounce; don't push enemy into floor
        DamageEnemy(b);
        return;
    }

    if (IsStandingOnDynamicBox(a, b, c)) {
        a.vy = 0.0f;
        a.onGround = true;
        // Carry logic handles horizontal riding separately
        return;
    }

    if (IsPushingCrateHorizontally(a, b, c)) {
        // Match push velocity smoothly instead of elastic bounce
        float pushVel = a.vx * 0.6f;
        a.vx = pushVel;
        b.vx = pushVel;
        return;
    }

    // 3. Fallback: standard elastic/inelastic impulse for physics props
    ApplyVelocityImpulse(a, b, c);
}

void UpdateMovingPlatforms(float dt) {
    for (auto& p : platforms) {
        float prevX = p.pos.x;
        float prevY = p.pos.y;

        MovePlatformAlongPath(p, dt); // Updates p.pos
        float dx = p.pos.x - prevX;
        float dy = p.pos.y - prevY;

        for (auto& e : entities) {
            // Case A: Entity was standing on this platform at the end of last frame
            if (e.standingOnPlatformId == p.id) {
                // Carry entity horizontally and vertically with the platform
                MoveAndResolveTilemapX(e, dx);
                MoveAndResolveTilemapY(e, dy);
                continue;
            }

            // Case B: Platform moved into a non-riding entity (side push, ceiling push, or scoop up)
            Contact c = TestAABB(p.GetAABB(), e.GetAABB());
            if (c.hit) {
                // Platform has invMass = 0, so entity takes 100% of the push-out
                float pushX = c.nx * c.penetration;
                float pushY = c.ny * c.penetration;

                MoveAndResolveTilemapX(e, pushX);
                MoveAndResolveTilemapY(e, pushY);

                // If pushed upward from below, entity lands on top of the platform
                if (c.ny < 0.0f && e.vy >= 0.0f) { // +Y down
                    e.vy = 0.0f;
                    e.onGround = true;
                    e.standingOnPlatformId = p.id;
                }
                // If pushed downward into the floor, trigger crush/squish check
                else if (c.ny > 0.0f && e.onGround) {
                    HandleEntityCrushed(e);
                }
            }
        }
    }
}


void FixedUpdate(float dt) {
    // 1. Move kinematic platforms first & carry entities standing on them
    UpdateMovingPlatforms(dt);

    // 2. Apply forces/input & resolve static tilemap collisions per entity
    for (auto& e : entities) {
        e.prevPos = e.pos;
        e.onGround = false;

        ApplyInputAndGravity(e, dt);

        // Sub-stepped axis-separated movement against static tilemap
        MoveAndResolveTilemapX(e, e.vx * dt);
        MoveAndResolveTilemapY(e, e.vy * dt);
    }

    // 3. Carry riders standing on top of dynamic boxes (crates/enemies)
    ApplyDynamicBoxCarrying();

    // 4. Resolve dynamic-vs-dynamic overlaps (2–4 solver iterations)
    const int SOLVER_ITERATIONS = 4;
    for (int iter = 0; iter < SOLVER_ITERATIONS; ++iter) {
        for (size_t i = 0; i < entities.size(); ++i) {
            for (size_t j = i + 1; j < entities.size(); ++j) {
                Contact c = TestAABB(entities[i].GetAABB(), entities[j].GetAABB());
                if (c.hit) {
                    ResolveDynamicPair(entities[i], entities[j], c);
                }
            }
        }
    }

    // 5. Re-snap against static tilemap so pushed entities never clip walls/floors
    for (auto& e : entities) {
        ResolveStaticOverlaps(e);
        CheckGrounded(e); // 1px downward check (tiles + top of dynamic boxes)
    }
}
~~~~





For a custom 2D platformer engine with fast-moving entities, combine axis-separated AABB resolution with velocity sub-stepping as your primary tilemap collision pipeline. It avoids the corner-snagging bugs of swept Minkowski math on multi-tile grids while giving you deterministic control over platformer physics.

1. Sub-Stepping Loop

Fast projectiles or dashing characters can skip over single tiles in one frame. Divide the frame's displacement into small increments—typically capped at half the entity's smallest dimension (or half a tile width)—and run the collision solver for each step.
* Step Count: steps = ceil(max(abs(dx), abs(dy)) / maxStepSize)
* Benefit: Guarantees an entity never moves far enough in one iteration to miss a solid grid cell.

2. Axis-Separated Grid Resolution

For each sub-step, resolve the X-axis completely before moving on the Y-axis:
1. Move X: Add stepX to the entity's X position.
2. Query Overlapping Tiles: Compute the min/max tile indices overlapped by the entity's AABB (floor(min / tileSize) to floor((max - epsilon) / tileSize)).
3. Resolve X: If any overlapped tile is solid, snap the entity's leading edge flush against the tile boundary (tileX * tileSize or (tileX + 1) * tileSize) and zero out X velocity.
4. Move & Resolve Y: Repeat the exact same process for stepY using the updated X position.

3. Essential Platformer Edge Cases

* Epsilon Inset: Subtract a tiny epsilon (e.g., 0.001f) from the max bounds when calculating tile indices so an entity resting flush at x = 32.0 on a 32px grid doesn't falsely register an overlap with tile index 1.
* Internal Edge Snags: Resolving X and Y separately naturally prevents an entity from catching on flat seams between adjacent floor or wall tiles.
* Slopes & One-Way Platforms: Handle one-way platforms only during downward Y resolution when the entity's previous bottom edge was above the tile's top edge. For slopes, evaluate surface height y(x) at the entity's horizontal center or leading edge during the Y pass.


## Moving Platforms

To handle moving platforms in an axis-separated tilemap engine, 
	* update platforms first to carry riders and push intersecting entities, 
	* then run the entity's standard tilemap collision pass
Doing this in two distinct phases prevents jittery rider detachment and ensures entities pushed by a platform still collide cleanly with solid world tiles.

For a tilemap AABB controller, the ideal single-frame tick runs moving platforms -> sub-stepped X resolution -> sub-stepped Y resolution -> ground/corner forgiveness -> entity/trigger overlaps.

1. Moving Platforms (Pre-Pass)

• Carry riders first: Move each platform by plat_dx, plat_dy and apply that delta directly to any actor standing on it (or clinging to its side).
• Push overlapping actors: If a moving platform sweeps into an actor, push the actor flush with the platform's leading edge—squishing/crushing them if that push drives them into a solid tile.

2. Sub-stepped Tilemap AABB Resolution

Compute the total movement dx = vx * dt and dy = vy * dt. If abs(dx) or abs(dy) exceeds half a tile (or a fraction of the actor's width/height), split the move into N equal sub-steps so fast movement never tunnels through single tiles.


Frame Update Order

1. Move Platforms: Compute each platform's frame delta (platformDx, platformDy).
2. Apply Rider & Push Displacement: Before updating the platform's final world position (or immediately after, using its pre-move bounds), identify riders and pushed entities, and move them through the tilemap.
3. Move Entities: Run normal gravity, player input, and MoveAndCollide against both static tiles and moving platforms.

Riding vs. Pushing

Before moving a platform by (dx, dy), check every dynamic entity against the platform's pre-move AABB:
* Pushing (Overlap after platform moves): If the platform's new AABB overlaps an entity, push the entity along the platform's movement axis until it is flush with the platform's leading edge (platform.x + platform.w or platform.x - entity.w).
* Carrying (Standing on top): If the entity is grounded on top of the platform (abs((entity.y + entity.h) - platform.y) <= eps and horizontal bounds overlap), carry the entity by the platform's full (dx, dy)—unless the entity was already pushed on that axis.

Resolving Against Static Tiles (Crush Prevention)

Never blindly add platformDx or platformDy directly to an entity's coordinates. Instead, pass the carry/push delta into your tilemap collision solver (MoveAndCollideWithTiles) so the carried entity stops against static walls or ceilings.
* Wall Scraping: If a horizontal platform carries a player into a static wall, the tilemap solver stops the player flush against the wall while the platform slides underneath them.
* Crush Detection: After pushing an entity out of a moving platform and resolving against static tiles, check if the entity still overlaps the platform's new AABB. If it does, the entity is pinned between the platform and a solid tile—trigger your crush callback (damage, squish, or teleport).


## Key Implementation Details

* Upward Y Movement: When a platform moves up (dy < 0), it naturally intersects the rider's feet and handles them via the push branch. Explicitly pulling the rider down when dy > 0 prevents the player from briefly losing onGround state and triggering fall animations every frame.
* Include Platforms in Entity Solver: During step 3 (normal entity movement), treat moving platforms as solid AABBs alongside static tiles so jumping into the underside of a platform or walking into its side resolves cleanly.
* Momentum Inheritance: When a player jumps off a moving platform, optionally add plat.vx (or a clamped fraction of it) to the player's horizontal velocity so jumps feel natural.

## About Current Collision Code 
 
### Three Subtle Edge Cases to Tighten Up in Your Code

Your implementation is solid, though three subtle bugs can appear during edge-case gameplay:

1. onGround Flicker When Standing Still (dy == 0.0f)

In MoveEntity, you set e->onGround = false; at the top of the function. However, inside ResolveY:
~~~~ cpp
if (dy == 0.0f) return;
~~~~ 

If your gravity accumulator ever produces dy == 0.0f on a frame while the player is resting on the floor (or if MoveEntity is called twice in a frame with 0 vertical delta), ResolveY returns early and leaves e->onGround stuck at false.

* Fix: Either ensure gravity is always applied before MoveEntity so dy > 0.0f when grounded, or do a 1-pixel downward ground probe if dy == 0.0f.

2. prevBottom Inside the Sub-Step Loop

In ResolveY, prevBottom is computed per sub-step, which works well for flat tiles. However, if an entity moves downward very fast across multiple sub-steps, ensure EPS is slightly larger than floating-point drift (e.g., 0.01f in pixel units or 0.001f in meter units) so prevBottom > tileTop + EPS doesn't falsely reject a valid landing due to float rounding from totalDy / steps.

3. Overlapping Spawn / Crush State

If dx > 0.0f and ResolveX snaps e->box.center.x backward, TileLeft(tx) - e->box.halfW places the right edge at the exact tile boundary. Because WorldToTileCol(tileLeft) maps to tx (the solid tile itself), if MoveEntity runs another iteration or if ResolveY runs immediately after without + EPS, maxTx would include tx.
* Why your code survives this: You already included + EPS and - EPS in ResolveY's minTx/maxTx calculation, which prevents ResolveY from catching on the wall you just snapped against in ResolveX. Make sure EPS is strictly greater than float precision error at your world coordinates (e.g., 1e-3f).



## Frame Order to add Moving Platforms 

// update moving platforms first, carry/push riding/overlapping entities, apply regular movement/velocity and resolve collisions against static tiles and other dynamic objects

Frame order
1. Update moving platforms : 
	* Compute each platform displacement (delta = new_pos - old_pos). 
	* If platforms collide with static tiles/bounds, resolve them cleanly first so their delta is exact
2. Carry riders and push overlapping actors : 
	* Move entities standing on a platform by platform.delta and optionally transfer platform velocity on jump/detach. 
	* If a moving platform sweeps into an entity from side or below, push the entity out along the platform's motion axis before normal collision passes
3. Integrate entity velocities & apply forces : 
	* Apply gravity, horizontal acceleration, jump impulses, friction to the player, enemies, crates, projectiles
4. Resolve collisions (static tiles & other objects) : 
	* Move each entity axis by axis (typically X then Y) or sweep/resolve against the tilemap first so characters do not end up in static terrain. 
	* Resolve entity vs entity collisions (solid actors, crates, triggers/hit boxes) after or alongside tile resolution, re-checking static tilesif pushing an actor moves it into a wall
5. Render..


Key Edge Cases to Watch

* One-way platforms: Check vertical crossing (prev_bottom <= platform_top and curr_bottom >= platform_top) while moving downward, and ignore when jumping up or dropping through.
* Platform crushing: If a moving platform pushes an entity into a solid static tile with nowhere to go, either eject the entity to a safe side, stop the platform, or trigger crush/hazard behavior.
* Fixed timestep (dt): Run movement and collision steps on a fixed update tick so platform deltas and collision contacts stay deterministic.

