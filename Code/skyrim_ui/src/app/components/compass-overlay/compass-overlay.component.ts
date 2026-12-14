import { ChangeDetectionStrategy, Component, OnDestroy, OnInit } from '@angular/core';
import { Subscription } from 'rxjs';
import { ClientService } from 'src/app/services/client.service';

export interface CompassMarker {
  /** 0 = party member, 1 = ping. */
  kind: number;
  id: number;
  distance: number;
  /** Horizontal position inside the strip, in percent. */
  left: number;
  /** True when the marker sits outside of the visible arc and sticks to the edge. */
  clamped: boolean;
}

@Component({
  selector: 'app-compass-overlay',
  templateUrl: './compass-overlay.component.html',
  styleUrls: ['./compass-overlay.component.scss'],
  changeDetection: ChangeDetectionStrategy.OnPush,
  standalone: false,
})
export class CompassOverlayComponent implements OnInit, OnDestroy {
  /**
   * Half of the arc the vanilla compass shows, in degrees. The compass is wrapped around the player,
   * so the outer edges are 90 degrees to the left and right.
   */
  private readonly fovDegrees = 90;

  /** Width of the strip in percent of the screen width. Calibrate this for the used HUD scale. */
  public readonly widthPercent = 34;

  /** Skyrim measures distances in units, roughly 70 of them make a meter. */
  private readonly unitsPerMeter = 70;

  public markers: CompassMarker[] = [];

  private subscription: Subscription;

  constructor(private readonly client: ClientService) {}

  public ngOnInit(): void {
    this.subscription = this.client.compassMarkersChange.subscribe(payload =>
      this.update(payload),
    );
  }

  public ngOnDestroy(): void {
    this.subscription?.unsubscribe();
  }

  public getDistanceLabel(marker: CompassMarker): string {
    return `${Math.round(marker.distance / this.unitsPerMeter)}m`;
  }

  private update(payload: string): void {
    const markers: CompassMarker[] = [];

    for (const entry of payload.split(';')) {
      if (entry.length === 0) {
        continue;
      }

      const parts = entry.split(':');
      if (parts.length !== 4) {
        continue;
      }

      const bearing = Number(parts[2]);
      if (isNaN(bearing)) {
        continue;
      }

      const clamped = Math.max(-this.fovDegrees, Math.min(this.fovDegrees, bearing));

      markers.push({
        kind: Number(parts[0]),
        id: Number(parts[1]),
        distance: Number(parts[3]),
        left: 50 + (clamped / this.fovDegrees) * 50,
        clamped: clamped !== bearing,
      });
    }

    // Pings are drawn first, that way they never end up behind a party member.
    markers.sort((a, b) => b.kind - a.kind);

    this.markers = markers;
  }
}
