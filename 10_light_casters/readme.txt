Directional light:
Simulates a light source that is far away (e.g the sun). All light rays are modeled as parallel and have the same direction.
This light source has a direction vector instead of a position vector.

Point light:
A point light has a position and illuminates in every direction.
The light intensity gets smaller for greater distances from the light source.
The attenuation factor is calculated with this formula:
F_att = 1 / (K_c + K_l * d + K_q * d^2)
d: Distance to the light source
K_c: constant term. Usually set to 1. Used to ensure the denominator never gets smaller than 1.
K_l: linear term. Reduces the light intensity linearly.
K_q: quadratic term. Sets a quadratic decrease for the light intensity.

Spotlight:
A spotlight has a position, direction and a cutoff angle that specifies the radius of the spotlight.
To simulate the effect of smooth edges, the spotlight should have an inner and an outer cone.
The light intensity for a point between the inner and the outer cone should be between 0 and 1 (without attenuation).
Formula to calculate the light intensity between inner and outer cone (without attenuation):
I = (theta - gamma) / (phi - gamma)
theta: cosine of angle to fragment
gamma: cosine of angle of outer cone (measured from spotlight direction vector)
phi: cosine of angle of inner cone (measured from spotlight direction vector)
